# CPP Multithreaded Chat App

A terminal-based multi-client chat application built from scratch in C++ using raw POSIX (Berkeley) sockets — no external networking libraries. One server relays messages between any number of connected clients in real time, over TCP.

Built as a hands-on project to learn low-level socket programming, multithreading, and mutex-based synchronization in C++.

## Features

- **Multi-client support** — any number of clients can connect and chat simultaneously, each handled on its own thread
- **Real-time message relay** — messages sent by one client are instantly broadcast to all others through the server
- **Usernames** — each client identifies itself on connect; messages are tagged with the sender's name
- **Join/leave notifications** — all clients are notified when someone connects or disconnects
- **Timestamps** — every message is stamped with the time and date it was sent
- **Message history** — the server keeps an in-memory log of all messages sent during its session and writes it to `chat_log.txt` on shutdown (Ctrl+C)
- **Thread-safe design** — the shared list of connected clients is protected with a mutex to prevent race conditions

## Tech Stack

- **Language:** C++17
- **Networking:** POSIX sockets (`<sys/socket.h>`, `<netinet/in.h>`, `<arpa/inet.h>`)
- **Concurrency:** `std::thread`, `std::mutex`
- **Environment:** Linux / WSL (Windows Subsystem for Linux)

## Project Structure

```
cpp-chat/
├── common.h            # Shared constants and headers used by server and client
├── message_logger.h    # Message struct + declarations for saving chat history to file
├── message_logger.cpp  # Formats timestamps and writes messages to chat_log.txt
├── server.cpp          # Multithreaded TCP server — accepts clients, relays messages
├── client.cpp          # Terminal chat client — connects, sends/receives concurrently
└── README.md
```

## How It Works

- The **server** binds to a port and listens for incoming TCP connections. Every time a client connects, the server spawns a dedicated thread to handle that client's messages, so multiple clients can be active at once without blocking each other.
- Each **client** runs two things concurrently: a background thread that listens for incoming messages from the server, and the main thread that reads keyboard input and sends it — so you can type and receive messages at the same time.
- All connected clients are tracked in a shared map on the server, protected by a mutex so multiple threads can safely read/update it as clients join and leave.
- All messages sent during a session are buffered in memory, then written out to `chat_log.txt` when the server is shut down with Ctrl+C.

## Prerequisites

- A Linux environment (native Linux, or **WSL** on Windows)
- `g++` with C++17 support
- `pthread` (included by default on Linux/WSL)

## Build

```bash
g++ -std=c++17 -Wall -pthread server.cpp message_logger.cpp -o server
g++ -std=c++17 -Wall -pthread client.cpp -o client
```

## Run

Start the server first, in its own terminal:

```bash
./server
```

Then run the client in a separate terminal for each user who wants to join:

```bash
./client
```

You'll be prompted for a username, after which you can start typing messages. Open as many terminals running `./client` as you like — all connected clients can chat with each other through the server.

When you're done, press **Ctrl+C** in the server's terminal to shut it down and save the session's messages to `chat_log.txt`.

## Possible Future Improvements

- Switch to a `select()`/`poll()`/`epoll()`-based single-threaded event loop as an alternative architecture
- ~~Persist message history to a file~~ ✅ Done
- Support private/direct messages between specific clients
- Add chat rooms/channels
- Port to Winsock2 for native Windows support (no WSL dependency)

## License

This project is for educational purposes. Feel free to fork and build on it.