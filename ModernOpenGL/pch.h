// Engine.h : fichier Include pour les fichiers Include système standard,
// ou les fichiers Include spécifiques aux projets.

#pragma once

#include <Logs/LogMacros.h>
#include <iostream>
#include <shader.h>
#include <application.h>
#include "buffer.h"
#include "Mesh.h"
#include "ResourceManager.h"
#include <Light.h>
#include <glad.h>
#include <scene.h>
#include <ThreadsManager.h>
#include <vector>
#include <string>
#include <future>
#include <tracy/Tracy.hpp>

DECLARE_LOG_CATEGORY_EXTERN(LogTest)