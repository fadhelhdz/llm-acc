# 2025-05-21T23:46:16.437717
import vitis

client = vitis.create_client()
client.set_workspace(path="LLM_acc")

comp = client.get_component(name="rotary_encoding")
comp.run(operation="C_SIMULATION")

vitis.dispose()

