# 2025-05-26T19:10:53.429200100
import vitis

client = vitis.create_client()
client.set_workspace(path="LLM_acc")

vitis.dispose()

