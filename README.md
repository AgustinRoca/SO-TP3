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

The client connects to `127.0.0.1:23423` and sends each line typed on standard input as an answer. Start the server
from `TP/new_server`: the quine challenge compiles and runs `quine.c` from the current directory. The provided binary
`TP/server` is played the same way.

## Contents

- `TP/new_server/`: our server (challenges, answers checked by MD5 hash, quine solution in `quine.c`).
- `TP/client/`: the client.
- `TP/server`: the server binary provided by the course.
- `Tools/`: reverse engineering material: a Ghidra project, `decodeStrings.py` (decodes the strings hidden in the
  binary) and the encoded/decoded data.
- `easters.txt`: notes on the hidden challenges.

## Status

Finished coursework, not maintained.

## License

[MIT](LICENSE) for our code. `TP/server` and the challenge texts belong to the course.
