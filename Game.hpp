#pragma once

#include <glm/glm.hpp>
#include "Physics.hpp"

#include <cmath>
#include <string>
#include <list>
#include <vector>

struct Connection;
struct Object;

//Game state, separate from rendering.

//Currently set up for a "client sends controls" / "server sends whole state" situation.

enum class Message : uint8_t {
	C2S_Controls = 1, //Greg!
	S2C_State = 's',
	//...
};

//which sprite to draw (index into the client's loaded sprites):
enum class SpriteId : uint8_t {
	Default = 0,
	Hands   = 1,
	Cart    = 2,
	PC      = 3,
	Probe   = 4,
	Turbine = 5,
	Chamber = 6,
	Wall    = 7,
	Count   = 8
};

//used to represent a control input:
struct Button {
	uint8_t downs = 0; //times the button has been pressed
	bool pressed = false; //is the button pressed now
};

//state of one player in the game:
struct Player {
	//player inputs (sent from client):
	struct Controls {
		Button jet;  //space: push forward
		Button grab; //S: press = grab, release = throw what's held forward
		Button restart; //R restarts the shared round
		Button turn_cc, turn_c; //A / D: rotate counter-clockwise / clockwise while held

		void send_controls_message(Connection *connection) const;

		//returns 'false' if no message or not a controls message,
		//returns 'true' if read a controls message,
		//throws on malformed controls message
		bool recv_controls_message(Connection *connection);
	} controls;

	//player state (sent from server):
	glm::vec2 position = glm::vec2(0.0f, 0.0f);
	float rotation = 0.0f;	// radians, around the z-axis (out of the screen)

	//unit facing direction; rotation 0 faces up (+y):
	glm::vec2 forward() const { return glm::vec2(-std::sin(rotation), std::cos(rotation)); }

	//sprite used to draw this player:
	SpriteId sprite = SpriteId::Hands;

	uint32_t id = 0;
	float boarding = 0.0f; //seconds of uninterrupted boarding
	bool holding = false;
	bool anchored = false;
	uint8_t jets_left = 0; //set on spawn
	bool jet_used = false;
	float jet_recharge = 0.0f; //server only: seconds charged toward the next jet
	float held_rotation = 0.0f; //server only: held object's rotation relative to the player's, fixed at the grab
	bool can_grab = false; //something is in grab range right now (drives the grab prompt)

	//server only: objects in grab range, kept by Game::on_grab_range_enter / on_grab_range_exit
	std::vector< Object * > grab_candidates;

	// physics
	PhysicsEngine::PhysicsProp pp;
};

//state of one non-player object in the game (sent from server):
struct Object {
	//sprite used to draw this object:
	SpriteId sprite = SpriteId::Default;

	//transform:
	glm::vec2 position = glm::vec2(0.0f, 0.0f);
	float rotation = 0.0f;	// radians
	glm::vec2 scale = glm::vec2(1.0f, 1.0f);
	float width = 0.12f;	// world-space width

	// physics
	PhysicsEngine::PhysicsProp pp;
};

struct Camera
{
	glm::vec2 position = glm::vec2(0.0f);	// world-space point at the center of the view
	float rotation = 0.0f;
};

struct Game {
	std::list< Player > players; //(using list so they can have stable addresses)
	Player *spawn_player(); //start a round when both players have joined
	void remove_player(Player *); //remove player from game (may also, e.g., play some despawn anim)

	std::list< Object > objects; //non-player objects

	enum class MatchState : uint8_t { Waiting, Playing, Escaped, Timeout, Disconnected, Draw };
	MatchState match_state = MatchState::Waiting;
	float time_left = RoundTime;
	uint32_t winner = 0;
	uint32_t next_player_id = 1;
	void start_round();
	static bool in_boarding_area(glm::vec2 const &position);
	inline static constexpr float RoundTime = 60.0f;
	inline static constexpr float BoardingTime = 3.0f;
	inline static constexpr float BoardingSpeed = 0.15f;

	//state update function:
	void update(float elapsed);

	//---- communication helpers ----

	//used by client:
	//set game state from data in connection buffer
	// (return true if data was read)
	bool recv_state_message(Connection *connection);

	//used by server:
	//send game state.
	//  Will move "connection_player" to the front of the front of the sent list.
	void send_state_message(Connection *connection, Player *connection_player = nullptr) const;

	// level of the game
	enum class Level : uint8_t {
		Menu = 0,
		Solo = 1,
		Arena = 2,
		Count = 3
	};
	Game(Level level = Level::Arena);
	Level level;

	// 2d-camera
	Camera camera;

	//constants:
	//the update rate on the server:
	inline static constexpr float Tick = 1.0f / 30.0f;

	// global tick count
	uint32_t tick = 0;

	//Menu bounds stay small; solo and multiplayer share the larger arena.
	inline static constexpr glm::vec2 MenuMin = glm::vec2(-1.6f, -1.0f);
	inline static constexpr glm::vec2 MenuMax = glm::vec2( 1.6f,  1.0f);
	inline static constexpr glm::vec2 ArenaMin = glm::vec2(-4.8f, -1.5f);
	inline static constexpr glm::vec2 ArenaMax = glm::vec2( 4.8f,  1.5f);

	//escape chamber and boarding area:
	inline static constexpr glm::vec2 EscapePosition = glm::vec2(-4.35f, 0.0f);
	inline static constexpr float EscapeHeight = 0.30f;
	inline static constexpr glm::vec2 EscapeAreaMin = glm::vec2(-4.27f, -0.18f);
	inline static constexpr glm::vec2 EscapeAreaMax = glm::vec2(-3.99f, 0.18f);

	//player constants:
	inline static constexpr float PlayerRadius = 0.09f;
	inline static constexpr float JetImpulse = 0.4f; //per jet; an empty-handed player gains 0.6 units/s
	inline static constexpr uint8_t JetCount = 3;    //max jets per player
	inline static constexpr float JetRechargeTime = 45.0f; //seconds to recharge one jet while below JetCount
	inline static constexpr float GrabRange = 0.05f; //gap between colliders that still counts as in reach
	inline static constexpr float ThrowImpulse = 0.3f; //held object gets +J forward, the thrower -J
	inline static constexpr float GripImpulse = 1.2f;  //a hit harder than this knocks a player off what it anchors to
	inline static constexpr float PlayerRotSpeed = 1.0f;	// how fast player can rotate (radians / second)
	inline static constexpr float PlayerSpriteFacing = 0.5f * float(M_PI);	// direction the player sprite faces at rotation 0

	//grab range bookkeeping, called by update when an object comes into / leaves a player's reach:
	void on_grab_range_enter(Player &player, Object &object);
	void on_grab_range_exit(Player &player, Object &object);

	// camera constants
	float cam_move_speed = 3.0f;
	float cam_rot_speed = 6.0f;
};
