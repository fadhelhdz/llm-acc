# 2025-05-27T15:05:25.659195500
import vitis

client = vitis.create_client()
client.set_workspace(path="LLM_acc")

comp = client.get_component(name="rotary_encoding")
comp.run(operation="SYNTHESIS")

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="CO_SIMULATION")

vitis.dispose()

