# Lab 7: UDP Client-Server Programs

## Run in your Codespace terminal

Every question is a client and server pair, so each needs **two terminal
tabs**: start that question's server first, then run its client against
it. To open a second tab, click the `+` in the terminal panel, or use
`Terminal -> New Terminal`.

Each question below uses its own port, 9071 through 9076, so you can
leave several pairs running in different tabs without collisions. Each
block is self-contained and copy-paste safe from any directory: it
`cd`s straight to this folder and restores the executable bit before
running (the bit does not survive a fresh clone). These use the
standard Codespaces path, `/workspaces/Computer-Networks`; if you
cloned elsewhere, swap in your own path.

### 7.1 Message Exchange with Acknowledgment

Terminal 1:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.1_message_ack_server 9071
```

Terminal 2:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.1_message_ack_client 127.0.0.1 9071
```

Type a message on the client. It's sent to the server, which prints it,
then prompts you (in the server's terminal) to type an acknowledgment
back. The client prints that acknowledgment and both sides exit, this
is a single exchange, not a loop, see 7.6 for the looping version.

### 7.2 Simple Calculator

Terminal 1:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.2_calculator_server 9072
```

Terminal 2:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.2_calculator_client 127.0.0.1 9072
```

Enter a number, an operator (`+ - * /`), and a second number when
prompted. The server computes the result and sends it back. Dividing
by zero returns an error message instead of crashing either side.

### 7.3 String Reversal Service

Terminal 1:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.3_reverse_string_server 9073
```

Terminal 2:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.3_reverse_string_client 127.0.0.1 9073
```

Type `hello` and `olleh` comes back.

### 7.4 Even/Odd Checker

Terminal 1:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.4_even_odd_server 9074
```

Terminal 2:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.4_even_odd_client 127.0.0.1 9074
```

Type `17` and `17 is Odd` comes back.

### 7.5 Uppercase Conversion

Terminal 1:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.5_uppercase_server 9075
```

Terminal 2:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.5_uppercase_client 127.0.0.1 9075
```

Type `hello world` and `HELLO WORLD` comes back.

### 7.6 Continuous Message Exchange

Terminal 1:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.6_continuous_exchange_server 9076
```

Terminal 2:

```bash
cd "/workspaces/Computer-Networks/Lab 7 - UDP Client-Server Programs"
chmod +x run_*
./run_7.6_continuous_exchange_client 127.0.0.1 9076
```

The client speaks first each round, the server replies, and it keeps
going back and forth. Type `exit` on either side (client or server
terminal) to end the session for both.

### From the repo root instead

Server and client share a number, so give the full name rather than
just `7.2`:

```bash
cd /workspaces/Computer-Networks
chmod +x run
./run 7.2_calculator_server 9072
./run 7.2_calculator_client 127.0.0.1 9072
```

### If the port is already in use

Pick a different number. Every program takes the port as an argument:

```bash
./run_7.X_..._server <port>              # default: 8080
./run_7.X_..._client <server_ip> <port>  # defaults: 127.0.0.1 8080
```

## Questions

| No. | Server | Client | What it does |
|-----|--------|--------|---------------|
| 7.1 | `7.1_message_ack_server.c` | `7.1_message_ack_client.c` | Client sends a keyboard-typed message; server displays it and sends back a keyboard-typed acknowledgment |
| 7.2 | `7.2_calculator_server.c` | `7.2_calculator_client.c` | Client sends two numbers and an operator (`+ - * /`); server computes and returns the result |
| 7.3 | `7.3_reverse_string_server.c` | `7.3_reverse_string_client.c` | Server reverses the received string and sends it back |
| 7.4 | `7.4_even_odd_server.c` | `7.4_even_odd_client.c` | Server determines whether the received integer is even or odd |
| 7.5 | `7.5_uppercase_server.c` | `7.5_uppercase_client.c` | Server converts the received string to uppercase and sends it back |
| 7.6 | `7.6_continuous_exchange_server.c` | `7.6_continuous_exchange_client.c` | Client and server continuously exchange typed messages in a loop; either side can end it by sending `exit` |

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
  parameter, which is how every server in this lab learns the client's
  address to reply to without ever having "connected" to it.
- **Datagrams, not a byte stream.** Each `sendto()` call is one discrete
  packet; the matching `recvfrom()` gets exactly those bytes, never
  merged with another call the way TCP can merge two `send()`s (see Lab
  4's README on message framing). This is why 7.2's client can send
  `"12 + 5"` as one datagram and the server can parse it with a single
  `sscanf()`, no framing scheme needed.
- **No delivery guarantee.** TCP retransmits and orders automatically;
  UDP does not. A datagram can be dropped, duplicated, or arrive out of
  order and neither side is told. This is the trade for UDP's lower
  overhead, and it's why UDP suits things like DNS lookups or streaming
  media over strict in-order delivery.

### Why 7.1 and 7.6 look similar but aren't

7.1 is a single request/reply: client sends once, server replies once,
both sides exit. 7.6 wraps the same `sendto()`/`recvfrom()` pair in a
loop on both sides, alternating turns (client sends, server replies,
repeat) until either side types `exit`. The loop is the only real
difference, the underlying UDP calls are identical, which is the same
relationship Lab 4 has between its one-shot 4.1 and its looping
4.4-4.6.

### The read/transform/send pattern (7.3-7.5)

Questions 7.3, 7.4, and 7.5 share one shape with Lab 4's 4.4-4.6:
`recvfrom()` a message, transform it, `sendto()` the result back. Only
the transform step changes:

- **7.3 (reverse)**: an in-place two-pointer swap, one index walking in
  from the start of the buffer, one from the end, meeting in the
  middle.
- **7.4 (even/odd)**: `sscanf()` the datagram as an integer and check
  `% 2`.
- **7.5 (uppercase)**: each byte is passed through `toupper()` in
  place. Reading each byte as `unsigned char` before the call avoids
  undefined behavior from a negative `char` value on bytes >= 128.

### 7.2's message format

Question 2 needs to send two numbers and an operator in one datagram.
Rather than three separate `sendto()` calls (which would need its own
framing to know where one value ends and the next begins), the client
formats everything into a single line, `"12 + 5"`, and the server
recovers all three fields with one `sscanf(buffer, "%lf %c %lf", &a,
&op, &b)`. This is the same reasoning as 7.2's answer to the theory
question above: one datagram is already one complete message, so
packing multiple values into it is simpler than trying to send them
separately.

## Design notes

- **`inet_pton()` over `inet_addr()`**, consistent with every TCP
  client in this repo: `inet_addr()` returns `INADDR_NONE`, itself a
  valid bit pattern, on some malformed input, so a parsing failure can
  silently look like a valid address. `inet_pton()` has an unambiguous
  return value.
- **Every server binds to `INADDR_ANY`**, so it accepts datagrams
  addressed to any of the machine's network interfaces, not just one
  specific local IP.
- **`fgets()` over `scanf("%s")`** in every interactive prompt:
  `scanf("%s")` stops at the first whitespace, silently truncating any
  multi-word message. `fgets()` reads the whole line.
- **Every server takes the port as `argv[1]`, every client takes the
  server IP and port as `argv[1]`/`argv[2]`**, both falling back to
  sensible defaults (`8080`, `127.0.0.1`) when omitted, matching Lab
  4's argument convention rather than hard-coding either value.
- **7.1-7.5 are one-shot**, matching how each question is phrased:
  one `recvfrom()`, one reply, then exit. Only 7.6 loops, since it's
  the one question that explicitly asks for continuous exchange.
