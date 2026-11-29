"""Módulos del analizador, en un solo sitio.

Los cuatro scripts que leen la base se ejecutan dentro del analizador y usan sus
módulos nativos. Aquí se importan una vez para que el resto no los nombre.
"""
import ida_bytes
import ida_name
import ida_segment
import ida_typeinf
import idautils
