// DocumentIO.h — formato propio `.crea` v0 (chunks con tamaño y CRC32).
#pragma once

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "Document.h"

// Guarda de forma atómica (temporal + rename). `thumbnailPng` puede ir vacío.
bool saveDocument(const Document& doc, const std::string& path,
                  const std::vector<uint8_t>& thumbnailPng, std::string* error);

std::unique_ptr<Document> loadDocument(const std::string& path, std::string* error);

// Comprueba la cabecera sin cargar el documento.
bool peekDocumentInfo(const std::string& path, int* width, int* height, uint32_t* layers,
                      std::string* error);
