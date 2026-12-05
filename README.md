# os-ctf-exercise

Third assignment (TP3) for Operating Systems (Sistemas Operativos) at ITBA, second semester of 2019, written in C.

The course provided a compiled server (`TP/server`) that runs a capture-the-flag style game: a client connects over TCP
and has to answer a series of challenges (hidden file descriptors, strings in the binary, Morse code, a quine, gdb, ...).
The assignment was to solve the game by reverse engineering the binary, and then to write a client and a server that
behaves like the provided one. The statement is in `TPE3 SO - 2019 Q2.pdf` (Spanish).

Authors: Agustín Roca ([@AgustinRoca](https://github.com/AgustinRoca)) and Nicolás Britos
([@nicobritos](https://github.com/nicobritos)).

## Build and run

Needs Linux, gcc and make.

```bash
make -C TP
cd TP/new_server && ./server    # listens on TCP port 23423
./TP/client/client              # in another terminal, from the repository root
```

The client connects to `127.0.0.1:23423` and sends each line typed (or piped) on standard input as an answer. The
challenges and the "correct"/"incorrect" replies appear on the server's terminal, not the client's. The client ends
when the server closes the connection: after the last challenge, or once the client's input ends.

Start the server from `TP/new_server`: the quine challenge compiles and runs `quine.c` from the current directory. The
provided binary `TP/server` is played the same way from `TP/`, which has its own copy of `quine.c` for that.

`make -C TP test` (also run by CI) starts the server, checks that an answer can't run commands on it, and then wins the
game with a client that sends all the answers at once.

**Warning:** the provided binary `TP/server` pastes each answer into a shell command and listens on every network
interface, so while it runs anyone who can reach port 23423 can run commands as you. Only play it on a machine that
isn't reachable from networks you don't trust. Our server had the same problem until 2026; it now passes the answer to
`md5sum` without the shell reading it.

## Contents

- `TP/new_server/`: our server (challenges, answers checked by MD5 hash, quine solution in `quine.c`). The
  `easter_egg()` function does nothing on purpose: its name is the answer to one challenge.
- `TP/client/`: the client.
- `TP/server`: the server binary provided by the course.
- `Tools/`: reverse engineering material: a Ghidra project, `decodeStrings.py` (decodes the strings hidden in the
  binary) and the encoded/decoded data.
- `easters.txt`: notes on the hidden challenges.

## Status

Finished coursework, not maintained. Some bugs were fixed in 2026: the command injection above, answers that arrived
together or split over TCP, the client not ending, the gdb challenge being unsolvable, and `decodeStrings.py` failing
on the plain-hex files.

Our server is less faithful than the assignment asked for: it has no `.whatAmI` section to find, some answers can be
read with `strings`, and the hidden challenges (`easters.txt`) aren't there.

## License

[MIT](LICENSE) for our code. `TP/server` and the challenge texts belong to the course.
