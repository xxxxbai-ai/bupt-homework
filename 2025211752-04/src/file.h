
#pragma once
#include "draw.h"
#include <stdio.h>

bool saveToFile(const char *filename, const drawState *state);

bool loadFromFile(const char *filename, drawState *state);

void traverseGraphicsWithPointer(const drawState *state);