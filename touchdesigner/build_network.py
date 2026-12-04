# Pegar en un Text DAT y "Run Script". Crea el COMP ue_bridge junto a ese DAT.
root = me.parent().create(baseCOMP, 'ue_bridge')

state = root.create(tableDAT, 'state')   # ultimo mensaje por direccion
state.clear()

dot = root.create(circleTOP, 'dot')
flash = root.create(constantTOP, 'flash')
mix = root.create(compositeTOP, 'mix')
out = root.create(outTOP, 'out1')
for op_ in (dot, flash):
    op_.par.outputresolution = 'custom'
    op_.par.resolutionw = 1080
    op_.par.resolutionh = 1080
dot.par.radiusx = 0.05
dot.par.radiusy = 0.05
flash.par.colorr = flash.par.colorg = flash.par.colorb = 0
# el destello se apaga en 0.4 s
for c in ('colorr', 'colorg', 'colorb'):
    getattr(flash.par, c).expr = "max(0, 1 - (absTime.seconds - parent().fetch('hit', -10)) / 0.4) * 0.5"
mix.par.operand = 'add'
mix.inputConnectors[0].connect(dot)
mix.inputConnectors[1].connect(flash)
out.inputConnectors[0].connect(mix)

cb = root.create(textDAT, 'callbacks')
cb.text = '''
AREA = 4.0  # metros de piso que cubre la proyeccion

def onReceiveOSC(dat, rowIndex, message, byteData, timeStamp, address, args, peer):
    state = parent().op('state')
    row = [address] + [str(a) for a in args]
    if state.row(address) is None:
        state.appendRow(row)
    else:
        state.replaceRow(address, row)
    if address == '/ue/actor/ball/transform':
        dot = parent().op('dot')
        dot.par.centerx = args[0] / AREA
        dot.par.centery = -args[2] / AREA
    elif address.startswith('/ue/event/'):
        parent().store('hit', absTime.seconds)
    return
'''

osc = root.create(oscinDAT, 'oscin')
osc.par.port = 7001
osc.par.callbacks = cb.name
