#pragma once

#include <SDL_image.h>
#include <cstring>
#include <string>

// This file contains some helper functions that are commonly used

char* GetExtension(const char* filepath);
IMG_InitFlags GetFlagsForFilepath(const char* filepath);
