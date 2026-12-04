"""Muestra los mensajes OSC recibidos: python monitor.py [puerto]"""
import socket, struct, sys

def read_str(b, i):
    end = b.index(b"\0", i)
    return b[i:end].decode(), (end + 4) & ~3

def parse(b):
    address, i = read_str(b, 0)
    tags, i = read_str(b, i)
    args = []
    for t in tags[1:]:
        if t in "if":
            args.append(struct.unpack_from(">" + t, b, i)[0]); i += 4
        elif t == "s":
            v, i = read_str(b, i); args.append(v)
    return address, args

if __name__ == "__main__":
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.bind(("0.0.0.0", int(sys.argv[1]) if len(sys.argv) > 1 else 7001))
    while True:
        print(*parse(s.recv(65535)), flush=True)
