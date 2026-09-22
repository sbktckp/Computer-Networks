# Lab 8: UDP Calculator Client-Server

A UDP calculator that differs from [Lab 7's 7.2 calculator](<../Lab 7 - UDP Client-Server Programs>)
in three ways: it works on integers (not floating point), the server
runs forever so it can serve any number of clients one after another
without being restarted, and it prints the requesting client's IP
address for every request.

## Run in your Codespace terminal

Two terminal tabs: start the server first, then run the client against
it. To open a second tab, click the `+` in the terminal panel, or use
`Terminal -> New Terminal`. These use the standard Codespaces path,
`/workspaces/Computer-Networks`; if you cloned elsewhere, swap in your
own path.

Terminal 1 (leave this running — it serves every client that connects):

```bash
cd "/workspaces/Computer-Networks/Lab 8 - UDP Calculator Client-Server"
chmod +x run_*
./run_8.1_calculator_server 9080
```

Terminal 2 (run as many times, or with as many concurrent clients, as
you like — the server keeps looping):

```bash
cd "/workspaces/Computer-Networks/Lab 8 - UDP Calculator Client-Server"
chmod +x run_*
./run_8.1_calculator_client 127.0.0.1 9080
```

Enter two integers and an operator (`+ - * /`) when prompted. The
server prints the client's IP, the two integers, the operator, and the
result, then goes back to waiting. Dividing by zero or sending an
unsupported operator gets an error message back instead of crashing
either side.

```
Client:
Enter first integer: 25
Enter second integer: 5
Enter operator: /
Sending request to server...
Result received from server: 5

Server:
UDP Calculator Server Started...
Listening on port 9080

Client IP Address: 127.0.0.1
First Integer: 25
Second Integer: 5
Operator: /
Result: 5
Waiting for next client request...
```

## On native Windows (no Codespace / WSL)

The source is cross-platform: it uses Winsock under `#ifdef _WIN32` and
BSD sockets otherwise, so it also builds with a native Windows
toolchain, no WSL or Git Bash required. With MinGW-w64's `gcc` on
`PATH`, from PowerShell:

```powershell
cd "Lab 8 - UDP Calculator Client-Server"
.\run_8.1_calculator_server.ps1 9080      # start this first, in its own window
```
```powershell
cd "Lab 8 - UDP Calculator Client-Server"
.\run_8.1_calculator_client.ps1 127.0.0.1 9080   # then this, in a second window
```

The `run_8.1_*` (no extension) scripts are the Bash equivalents, used
in Codespaces/WSL/macOS/Linux; both compile fresh each time they run,
so editing the `.c` file and re-running picks up the change immediately.

## Files

| File | Purpose |
|------|---------|
| `8.1_calculator_server.c` | UDP server: loops forever, handles one request at a time, prints client IP + operands + result, replies with the result or an error string |
| `8.1_calculator_client.c` | UDP client: prompts for two integers and an operator, sends one datagram, prints the reply |
| `run_8.1_calculator_server` / `run_8.1_calculator_client` | Bash wrappers: compile with `gcc` and run, for Codespaces/WSL/macOS/Linux |
| `run_8.1_calculator_server.ps1` / `run_8.1_calculator_client.ps1` | PowerShell wrappers: compile with `gcc` (MinGW-w64) and run, for native Windows |
