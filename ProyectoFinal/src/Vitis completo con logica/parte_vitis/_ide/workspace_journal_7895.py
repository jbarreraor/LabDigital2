# 2026-11-27T13:48:13.386779817
import vitis

client = vitis.create_client()
client.set_workspace(path="parte_vitis")

platform = client.get_component(name="platform")
status = platform.build()

comp = client.get_component(name="app_component")
comp.build()

vitis.dispose()

