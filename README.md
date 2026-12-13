# HackTrap

**One flipped bit. Game over for tampering.**

HackTrap is a university project that demonstrates **data integrity using SHA-256 hashing** over a TCP connection.

- The **client** reads a file, computes its SHA-256 hash, and sends the file + hash to the server.
- The **server** recomputes the hash from the received data and compares it with the received hash.
  - Hashes match: the data was not changed.
  - Hashes differ: the data was tampered with in transit.
- `index.html` is an interactive web demo explaining the idea.

## Team
- Ahmed Saleem (2603540)
- Minahil Ishfaq (2603534)
- Sardar Maaz (2603639)

## Project structure
```
hacktrap/
├── index.html        # Interactive web demo (GitHub Pages)
├── src/
│   ├── server.cpp    # TCP server, verifies hash
│   └── client.cpp    # TCP client, sends file + hash
├── samples/
│   └── sample.txt    # Test file
├── Makefile
└── README.md
```

## Requirements
- g++ (C++17)
- OpenSSL development library
  - Ubuntu/Debian: `sudo apt install build-essential libssl-dev`
  - macOS: `brew install openssl`
  - Windows: use WSL, or MinGW with OpenSSL (server.cpp has Winsock support; client.cpp targets Linux/macOS/WSL)

## Build
```bash
make
```

## Run
Open two terminals.

**Terminal 1 (server):**
```bash
./server
```

**Terminal 2 (client):**
```bash
./client
# Enter file path: samples/sample.txt
```

The server prints the received hash, the generated hash, and whether they match.

## Web demo
Open `index.html` in any browser, or view it online via GitHub Pages:
Settings > Pages > Source: `main` branch, `/ (root)`.

## Notes
- Server and client run on `127.0.0.1:8080`.
- The server accepts one connection, then exits.
- The server's receive buffer is 10,000 bytes, so keep test files small.
