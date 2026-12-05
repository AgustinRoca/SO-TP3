#!/bin/sh
# Smoke test: an answer can't run commands on the server, and a client that sends every answer at once wins the game
# (the server must split the answers and accept all 11, and the client must end when the server does).
set -e
cd "$(dirname "$0")/new_server"
export TERM=dumb # the server runs clear between challenges
log=$(mktemp)
marker=/tmp/so-tp3-injection-$$

start_server() {
    ./server > "$log" 2>&1 &
    server=$!
    i=0
    until ss -ltn | grep -q ':23423 '; do
        i=$((i + 1))
        [ "$i" -lt 50 ] || { echo "The server isn't listening"; exit 1; }
        sleep 0.1
    done
}

start_server
printf '%s\n' "\$(touch $marker)" "\"; touch $marker; echo \"" | timeout 20 ../client/client > /dev/null
wait "$server"
[ ! -e "$marker" ] || { echo "An answer ran a command on the server"; rm -f "$marker"; exit 1; }
echo "Injection: answers aren't run"

start_server
printf '%s\n' entendido '#0854780*' morse pistolero easter_egg .whatAmI indeterminado 'la gioconda' \
    'this is awesome' abalastro 'gdb es la hostia' | timeout 60 ../client/client > /dev/null
wait "$server"
correct=$(grep -c 'Respuesta correcta' "$log" || true)
rm -f "$log" quine
echo "Answers sent at once: $correct/11 accepted"
[ "$correct" -eq 11 ]
