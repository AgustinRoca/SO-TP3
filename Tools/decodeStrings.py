import os

# archivo a cargar tiene que contener pares de numeros en hexa (byte) y deben ser multiplo de 4 (leemos int)
# Los que no estan codificados asi (easter_egg.txt y mona_lisa.txt son texto UTF-8 en hexa) se decodifican como texto

DIVISOR = 0x56B


def read_input():
    try:
        return input('Write filepath (can be relative) to decode or nothing to exit\nFilepath: ')
    except (EOFError, KeyboardInterrupt):  # end of input or Ctrl-C
        return ''


# Doesn't save NULL. Raises ValueError if the text isn't encoded with the server's scheme
def parse_file(text):
    hex_iterator = (int(c, 16) for c in text if not c.isspace())
    out = []

    try:
        while True:
            i = m = n = 0
            while i < 4:
                j = b = 0
                while j < 2:
                    b |= next(hex_iterator)
                    if j == 0:
                        b <<= 4  # Nibble
                    j += 1
                m |= b
                if i < 3:
                    m <<= 8  # Byte
                i += 1

            # Invertimos el numero (maldito endianness)
            i = 0
            while i < 4:
                n |= m & 0xff
                if i < 3:
                    n <<= 8
                    m >>= 8
                i += 1

            if n > 0:
                if n % DIVISOR != 0:
                    raise ValueError('not encoded with the server\'s scheme')
                n = int(n / DIVISOR)
                out.append(n)  # a byte of UTF-8 text
    except StopIteration:
        pass
    return bytes(out).decode('utf-8')  # ValueError if it isn't


def main():
    input_str = read_input()
    while input_str != '':
        try:
            with open(input_str, 'r', encoding='ascii') as infile:
                text = infile.read()
            try:
                decoded = parse_file(text)
            except ValueError:
                decoded = bytes.fromhex(''.join(text.split())).replace(b'\0', b'').decode('utf-8')
            # Written only once decoded, so a failure doesn't empty an existing .dec.txt
            output_str = os.path.basename(input_str) + '.dec.txt'
            with open(output_str, 'w', encoding='utf-8', newline='') as outfile:
                outfile.write(decoded)
            print('Done "' + input_str + '"!')
        except Exception as e:
            print(e)

        input_str = read_input()

    print('Goodbye')


if __name__ == '__main__':
    main()
