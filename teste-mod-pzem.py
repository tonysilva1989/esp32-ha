# import minimalmodbus
# import time

# time.sleep(5)

# pzem = minimalmodbus.Instrument('COM9', 1)
# pzem.serial.baudrate = 9600
# pzem.serial.timeout = 1
# pzem.mode = minimalmodbus.MODE_RTU

# # Tensão (0x0000, escala 0.1V)
# tensao = pzem.read_register(0x0000, 1, functioncode=4)

# # Corrente (0x0001–0x0002, escala 0.001A)
# corrente = pzem.read_long(0x0001, functioncode=4) / 1000

# print(f"Tensão: {tensao:.1f} V")
# print(f"Corrente: {corrente:.3f} A")

import minimalmodbus
import time

time.sleep(2)

pzem = minimalmodbus.Instrument('COM9', 1)
pzem.serial.baudrate = 9600
pzem.serial.timeout = 1
pzem.mode = minimalmodbus.MODE_RTU

# Leitura crua
tensao_raw = pzem.read_register(0x0000, 0, functioncode=4)
corrente_raw = pzem.read_register(0x0001, 0, functioncode=4)

# Escalas reais do PZEM-004T V3.0
tensao = tensao_raw / 10
corrente = corrente_raw / 1000

print(f"Tensão: {tensao:.1f} V")
print(f"Corrente: {corrente:.2f} A")
