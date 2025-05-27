# 2025-05-26T19:44:37.610106900
import vitis

client = vitis.create_client()
client.set_workspace(path="LLM_acc")

comp = client.get_component(name="rotary_encoding")
comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="C_SIMULATION")

comp.run(operation="SYNTHESIS")

comp.run(operation="CO_SIMULATION")

comp.run(operation="PACKAGE")

