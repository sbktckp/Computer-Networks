# Lab 7: UDP Client-Server Programs

## Run in your Codespace terminal

This is a client and server pair, so it needs **two terminal tabs**:
start the server first, then run the client against it. To open a
second tab, click the `+` in the terminal panel, or use
`Terminal -> New Terminal`.

Each block below is self-contained and copy-paste safe from any
directory: it `cd`s straight to this folder and restores the
executable bit before running (the bit does not survive a fresh
clone). These use the standard Codespaces path,
`/workspaces/Computer-Networks`; if you cloned elsewhere, swap in your
own path.

Terminal 1:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.1_udp_server
```

Terminal 2:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.2_udp_client
```

No typing needed. The client sends `"Hello from client"`, the server
prints it and replies with `"Hello from server"`, and the client
prints that reply and exits. The server keeps running after that
single exchange (`recvfrom()` only serves one datagram in this code),
so `Ctrl+C` it when you're done.

### Running across two different computers

Unlike the TCP labs, this pair doesn't take the server address as a
command-line argument, since it's meant to demonstrate hard-coding a
peer's address the way `7.2_udp_client.c` does. If you're running the
server and client on two separate machines on the same network:

1. On the **server** machine, find its IP address (`ip addr` or
   `hostname -I` on Linux, `ipconfig` on Windows) and run
   `./run_7.1_udp_server`.
2. In `7.2_udp_client.c`, replace `"192.168.1.10"` with that server
   machine's actual IP address:

   ```c
   // Server computer's IP address
   inet_pton(AF_INET, "192.168.1.10", &servaddr.sin_addr);
   // "192.168.1.10" IP address of the computer whom client wants to connect
   ```

3. Run `./run_7.2_udp_client` on the client machine. `run_7.2_udp_client`
   recompiles from source every time, so the edit above takes effect
   immediately, no separate build step needed.

Both machines need to be reachable on the same network (same LAN, or
the port forwarded/opened through any firewall) since UDP has no
connection handshake to fail loudly if they can't reach each other,
a `sendto()` to an unreachable address can simply appear to hang on
the client's `recvfrom()`.

### From the repo root instead

```bash
cd /workspaces/Computer-Networks
chmod +x run
./run 7.1_udp_server
./run 7.2_udp_client
```

### If the port is already in use

Port 8080 is hard-coded in both files (`#define PORT 8080`), matching
the slides this lab is based on. To use a different port, edit the
`#define PORT` line in both `7.1_udp_server.c` and `7.2_udp_client.c`
before running, they must match.

## Questions

| No. | Server | Client | What it does |
|-----|--------|--------|---------------|
| 7.1 | `7.1_udp_server.c` | `7.2_udp_client.c` | Connectionless UDP exchange: client sends a greeting via `sendto()`, server receives it with `recvfrom()` and sends one back |

## Theory

### UDP vs the TCP labs (3-6)

Every prior socket lab used `SOCK_STREAM`, a connected, ordered, byte-stream
protocol: `connect()` on the client, `accept()` on the server, then a
persistent socket both sides `read()`/`send()` on. UDP (`SOCK_DGRAM`) has
none of that:

- **No `listen()`/`accept()`/`connect()`.** A UDP socket is usable for
  sending and receiving the moment it's created and (for the server)
  bound. There is no handshake and no notion of an established
  connection.
- **`sendto()`/`recvfrom()` instead of `send()`/`read()`.** Every send
  names its destination address explicitly, since the socket isn't tied
  to one peer. Every receive fills in *who it came from* via an output
  parameter, which is how the server in `7.1_udp_server.c` learns the
  client's address to reply to without ever having "connected" to it.
- **Datagrams, not a byte stream.** Each `sendto()` call is one discrete
  packet; the matching `recvfrom()` gets exactly those bytes, never
  merged with another call the way TCP can merge two `send()`s (see Lab
  4's README on message framing). Nothing here needed a framing scheme
  for that reason.
- **No delivery guarantee.** TCP retransmits and orders automatically;
  UDP does not. A datagram can be dropped, duplicated, or arrive out of
  order and neither side is told. This is the trade for UDP's lower
  overhead, and it's why UDP suits things like DNS lookups or streaming
  media over strict in-order delivery.

### `MSG_CONFIRM` and `MSG_WAITALL`

Both appear as the `flags` argument to `sendto()`/`recvfrom()`:

- **`MSG_CONFIRM`** (on the sending side) tells the link layer that
  forward progress happened, i.e. a valid reply was already received
  from this peer, so it doesn't need to re-probe the neighbor (ARP)
  before sending again. It's a Linux-specific optimization and has no
  effect on the data itself.
- **`MSG_WAITALL`** (on the receiving side) tells `recvfrom()` to block
  until the full requested length is available rather than returning as
  soon as anything arrives. For UDP, one `recvfrom()` already returns at
  most one whole datagram, so this mainly matters when the buffer is
  smaller than the incoming datagram.

### Why the client hard-codes an IP instead of taking one as an argument

The TCP clients in Labs 3-6 accept the server's address as a
command-line argument (`argv[1]`). `7.2_udp_client.c` instead calls

```c
inet_pton(AF_INET, "192.168.1.10", &servaddr.sin_addr);
```

with the address written directly into the source. This mirrors the
lab material, which hard-codes the peer's address to keep the
`sockaddr_in` setup isolated from `argv`/`atoi` parsing while that
material is being taught. The trade-off is that this address must be
edited and recompiled for every different server machine, see
"Running across two different computers" above.

## Design notes

- **`inet_pton()` over `inet_addr()`**, consistent with every TCP
  client in this repo: `inet_addr()` returns `INADDR_NONE`, itself a
  valid bit pattern, on some malformed input, so a parsing failure can
  silently look like a valid address. `inet_pton()` has an unambiguous
  return value.
- **The server binds to `INADDR_ANY`**, so it accepts datagrams
  addressed to any of the machine's network interfaces, not just one
  specific local IP.
- **This exchange is one-shot.** The server calls `recvfrom()` once,
  replies once, and exits; it does not loop to serve further clients
  the way the TCP echo/uppercase/reverse servers in Lab 4 do. Re-run
  `run_7.1_udp_server` for another exchange.
