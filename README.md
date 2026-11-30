# (TODO: your game's title)

Author: (TODO: your name)

Design: (TODO: In two sentences or fewer, describe what is new and interesting about your game.)

Networking: (TODO: How does your game implement client/server multiplayer? What messages are transmitted? Where in the code?)

Screen Shot:

![Screen Shot](screenshot.png)

How To Play:

Windows quick start: build with node Maekfile.js from the x64 Native Tools Command Prompt, then run dist/Newton3.exe.
On macOS/Linux, the game executable is dist/Newton3; server is dist/server.

- Extract the full folder before playing. Keep Newton3.exe, server.exe, SDL3.dll, Asset/ and Licenses/ together.
- The game opens into a playable menu. Move near a mode pod and stop to select it.
- Single Player: reach the escape pod before the timer expires.
- Multiplayer: the first player to board wins; there is no time limit.
- A / D: rotate counter-clockwise / clockwise.
- Hold S: grab. Release S: throw or push off.
- Space: use a jet burst. Jets recharge over time.
- R: restart (multiplayer requires two connected players).
- Esc: open the return-to-menu dialog during a match.
- Stop in the boarding area, or grab the escape pod and stay still, for three seconds to board.

Windows multiplayer:
- Host: HOST GAME > START SERVER > COPY IP > ENTER GAME.
- Guest: JOIN GAME > type or paste the host IP > CONNECT.
- Both computers need the same build and a network that permits direct communication. TCP port: 11451.
- Keep the host game open. Returning to the menu or closing it ends the room.
- Campus Wi-Fi may restrict connections; a personal hotspot can be used instead.
- The old separate Launcher.cpp program is no longer built or needed.

Sources: (TODO: list a source URL for any assets you did not create yourself. Make sure you have a license for the asset.)

This game was built with [NEST](NEST.md).

