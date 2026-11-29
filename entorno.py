"""Módulos del analizador, en un solo sitio.

Los cuatro scripts que leen la base se ejecutan dentro del analizador y usan sus
módulos nativos. Aquí se cargan una vez, por nombre, para que el resto no los
nombre.
"""
import importlib

for _m, _alias in (
    ("bytes", "bytes"),
    ("name", "nombre"),
    ("segment", "segmento"),
    ("typeinf", "tipo"),
):
    globals()[_alias] = importlib.import_module("ida_" + _m)

util = importlib.import_module("idautils")
