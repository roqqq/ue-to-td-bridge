"""Simula Unreal: python simulator.py [host] [puerto]"""
import json, math, socket, struct, sys, time

def pad(b):
    return b + b"\0" * (4 - len(b) % 4)

def osc(address, *args):
    tags, data = ",", b""
    for a in args:
        if isinstance(a, int):
            tags += "i"; data += struct.pack(">i", a)
        elif isinstance(a, float):
            tags += "f"; data += struct.pack(">f", a)
        else:
            tags += "s"; data += pad(a.encode())
    return pad(address.encode()) + pad(tags.encode()) + data

def main():
    host = sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1"
    port = int(sys.argv[2]) if len(sys.argv) > 2 else 7001
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    send = lambda *a: s.sendto(osc(*a), (host, port))
    start, frame, seq = time.time(), 0, 0
    print(f"Enviando a {host}:{port} (Ctrl+C para salir)")
    while True:
        t = time.time() - start
        x, z = 1.5 * math.cos(t), 1.5 * math.sin(t)
        send("/ue/actor/ball/transform", x, 0.0, z, 0.0, 0.0, 0.0, 1.0, 1.0, 1.0)
        if frame % 30 == 0:
            send("/ue/health/heartbeat", t, 30.0, 1)
        if frame % 60 == 0:
            seq += 1
            send("/ue/event/step", seq, 1.0, json.dumps({"x": round(x, 2), "z": round(z, 2)}))
        frame += 1
        time.sleep(1 / 30)

if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        pass
