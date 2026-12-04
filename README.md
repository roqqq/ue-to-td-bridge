# ue-to-td-bridge

![Projection mapping](docs/demo.png)

*Imagen ilustrativa de mapeo (foto propia con gráficos agregados), no es una salida del puente. El LiDAR y el blob tracking son externos y no están incluidos.*

Puente liviano de Unreal Engine a TouchDesigner por OSC (UDP, puerto 7001).
Ejemplo incluido: piso proyectado (un punto sigue al actor y destella con cada evento).

`Unreal (UeTdBridge) --OSC--> TouchDesigner --> proyector`

## Estado
- Simulador y monitor: probados en local.
- Script de TouchDesigner y plugin de Unreal: **sin probar todavía**.

## Probar sin Unreal
1. En TouchDesigner: crear un Text DAT, pegar `touchdesigner/build_network.py`, click derecho > Run Script.
2. En una terminal: `python tools/simulator.py`
3. Mirar `ue_bridge/out1`. Para proyectar, asignarlo a un Window COMP en el proyector.

Sin TouchDesigner: `python tools/monitor.py` muestra los mensajes (no correr ambos en el mismo puerto).

## Unreal (objetivo: 5.5, proyecto C++)
1. Copiar `unreal/Plugins/UeTdBridge` a `TuProyecto/Plugins/` y compilar.
2. Agregar el componente **UeTd Bridge** a un actor móvil; configurar `Id`, IP y puerto.
3. Marcar `Send Heartbeat` en un solo actor.
4. Eventos: llamar `Send Event` desde un Blueprint (por ejemplo en On Begin Overlap).

Esquema de mensajes: [docs/schema.md](docs/schema.md). Licencia MIT.
