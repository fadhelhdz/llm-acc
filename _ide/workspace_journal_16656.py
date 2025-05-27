# 2025-05-27T14:38:47.457980
import vitis

client = vitis.create_client()
client.set_workspace(path="LLM_acc")

comp = client.get_component(name="rotary_encoding")
comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="CO_SIMULATION")

comp.run(operation="C_SIMULATION")

vitis.dispose()

