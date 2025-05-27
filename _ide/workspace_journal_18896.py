# 2025-05-24T06:38:41.111132100
import vitis

client = vitis.create_client()
client.set_workspace(path="LLM_acc")

vitis.dispose()

