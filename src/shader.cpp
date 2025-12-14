#include "core/shader.h"


shader::shader(const std::string& vertex_path, const std::string& fragment_path)
{
	// get shader source code from file paths
	std::string vertex_code, fragment_code; {
		std::fstream v_shader_file(vertex_path, std::ios::in);
		
		if (v_shader_file.is_open())
		{
			spdlog::error("error opening vertex shader file {}", vertex_path);
			return;
		}

		v_shader_file >> vertex_code;

		v_shader_file.close();

		std::fstream f_shader_file(fragment_path, std::ios::in);

		if (f_shader_file.is_open())
		{
			spdlog::error("error opening fragment shader file {}", fragment_path);
			return;
		}

		f_shader_file >> fragment_code;

		f_shader_file.close();
	}

	unsigned int vertex, fragment;

	const char* c_v_shader_code = vertex_code.c_str();
	const char* c_f_shader_code = fragment_code.c_str();

	vertex = glCreateShader(GL_VERTEX_SHADER);

	glShaderSource(vertex, 1, &c_v_shader_code, NULL);
	glCompileShader(vertex);

	// check for shader compile errors
	int success;
	char infoLog[512];
	glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(vertex, 512, nullptr, infoLog);
		spdlog::error("ERROR::SHADER::VERTEX::COMPILATION_FAILED\n{}", infoLog);
	}

	fragment = glCreateShader(GL_FRAGMENT_SHADER);

	glShaderSource(fragment, 1, &c_f_shader_code, NULL);
	glCompileShader(fragment);

	glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(vertex, 512, nullptr, infoLog);
		spdlog::error("ERROR::SHADER::VERTEX::COMPILATION_FAILED\n{}", infoLog);
	}

	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertex);
	glAttachShader(shaderProgram, fragment);

	glLinkProgram(shaderProgram);
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

	if (!success)
	{
		glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
		spdlog::error("ERROR::SHADER::PROGRAM::LINKING_FAILED\n{}", infoLog);
	}

	glDeleteShader(vertex);
	glDeleteShader(fragment);

}

void shader::use()
{
	glUseProgram(shaderProgram);
}

void shader::setBool(const std::string& name, bool value) const
{

}

void shader::setInt(const std::string& name, int value) const
{
}

void shader::setFloat(const std::string& name, float value) const
{
}
