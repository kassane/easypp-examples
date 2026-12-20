import os

project = "Asio KV"
extensions = ["breathe"]
breathe_projects = {"kv": os.environ["EASYPP_DOXYGEN_XML"]}
breathe_default_project = "kv"
