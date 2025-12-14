#include "glad/glad.h"
#include "core/main_window.h"

#include "core/GLFW_callbacks.h"

namespace bleed::core {
	main_window::main_window(const window_config& config) : window(config), glfw_window_(nullptr), glfw_initialized_(false)
	{
		spdlog::info("Creating main window: {} ({}x{})", config.title, config.width, config.height);

		if (!glfwInit()) {
			spdlog::error("glfwInit failed");
			return;
		}
		glfw_initialized_ = true;

		// Set up WINDOW HINTS
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		if (config.resizable) {
			glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);
		}
		else {
			glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
		}
		on_start();
	}

	void main_window::on_start() {
		if (!glfw_initialized_) {
			spdlog::error("on_start called but GLFW not initialized");
			return;
		}

		glfw_window_ = glfwCreateWindow(get_width(), get_height(), get_title().c_str(), NULL, NULL);
		if (glfw_window_ == NULL) {
			spdlog::error("Failure Creating Window");
			glfwTerminate();
			glfw_initialized_ = false;
			return;
		}

		glfwMakeContextCurrent(glfw_window_);

		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
			spdlog::error("Failed to load GLAD");
			glfwDestroyWindow(glfw_window_);
			glfw_window_ = nullptr;
			glfwTerminate();
			glfw_initialized_ = false;
			return;
		}

		glViewport(0, 0, get_width(), get_height());

		glfwSetFramebufferSizeCallback(glfw_window_, framebuffer_size_callback);
		poll_events();
	}

	void main_window::poll_events() {
		if (!glfw_window_) return;

		while (!glfwWindowShouldClose(glfw_window_))
		{
			glClearColor(0.0f, 1.0f, 1.0f, 1.0f);
			glClear(GL_COLOR_BUFFER_BIT);
			glfwSwapBuffers(glfw_window_);
			update();
			glfwPollEvents();
		}
	}
	
	void main_window::update() {
		
	}

	GLFWwindow* main_window::get_glfw_window() const {
		return glfw_window_;
	}

	main_window::~main_window() {
		if (glfw_window_) {
			glfwDestroyWindow(glfw_window_);
			glfw_window_ = nullptr;
		}
		if (glfw_initialized_) {
			glfwTerminate();
			glfw_initialized_ = false;
		}
	}
}  // namespace bleed::core