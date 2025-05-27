# 2025-05-21T20:37:08.128888400
import vitis

client = vitis.create_client()
client.set_workspace(path="LLM_acc")

comp = client.create_hls_component(name = "rotary_encoding",cfg_file = ["hls_config.cfg"],template = "empty_hls_component")

comp = client.get_component(name="rotary_encoding")
comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="CO_SIMULATION")

comp.run(operation="PACKAGE")

comp.run(operation="IMPLEMENTATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

vitis.dispose()

