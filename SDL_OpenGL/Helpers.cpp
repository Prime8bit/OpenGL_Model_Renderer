// This file contains some helper functions that are commonly used
#include "Helpers.h"

char* GetExtension(const char* filepath)
{
	int index = 0, resultIndex = 0;
	char result[4]{ 0 };
	bool foundDot = false;
	while (filepath[index] != '\0')
	{
		if (foundDot)
		{
			result[resultIndex++] = std::tolower(filepath[index]);
		}
		if (filepath[index] == '.')
		{
			foundDot = true;
		}

		index++;
	}

	return result;
}

IMG_InitFlags GetFlagsForFilepath(const char* filepath)
{
	const char* extension = GetExtension(filepath);
	int index = 0;

	if (strcmp(extension, "jpg") == 0 || strcmp(extension, "jpeg") == 0)
		return IMG_INIT_JPG;
	if (strcmp(extension, "webp") == 0)
		return IMG_INIT_WEBP;

	// Default to PNG
	return IMG_INIT_PNG;
}
