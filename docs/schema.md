# Esquema OSC v1

| Dirección | Argumentos |
|---|---|
| `/ue/health/heartbeat` | float segundos desde el arranque, float fps, int versión (1) |
| `/ue/actor/<id>/transform` | float px py pz rx ry rz sx sy sz |
| `/ue/event/<name>` | int secuencia, float valor, string JSON |
| `/ue/cam/main` | float px py pz rx ry rz fov (horizontal) |

## Ejes y unidades (ya convertidos al enviar)
Metros y grados, sistema de TouchDesigner (Y arriba, mano derecha, -Z adelante).
`td = (ue.Y, ue.Z, -ue.X) / 100`. Rotación en orden Rx Ry Rz. Escala `(sy, sz, sx)`.

## Rendimiento
- Transforms a 30 Hz por defecto; subir a 60 solo si hace falta.
- UDP puede perder paquetes: la secuencia de eventos permite detectarlo.
- `<id>` y `<name>`: sin espacios ni `/`.
