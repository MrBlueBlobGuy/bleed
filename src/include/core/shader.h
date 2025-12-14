#pragma once

#include "pch.h"

#include <string>
#include <fstream>
#include <sstream>
#include <unordered_map>

struct shader
{
	shader(const std::string& vertexPath, const std::string& fragment_path);
	void use();
	void setBool(const std::string& name, bool value) const;
	void setInt(const std::string& name, int value) const;
	void setFloat(const std::string& name, float value) const;
	inline unsigned int* get_program_ptr() { return &shaderProgram; }
	unsigned int shaderProgram;
};