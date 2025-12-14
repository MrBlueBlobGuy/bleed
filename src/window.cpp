#include "core/window.h"

namespace bleed::core {

	std::string bleed::core::window::get_title() const {
		return std::string();
	}
	int window::get_width() const {
		return config_.width;
	}
	int window::get_height() const {
		return config_.height;
	}
	bool window::resizable() const {
		return config_.resizable;
	}
	bool window::fullscreen() const {
		return config_.fullscreen;
	}
	int window::get_pos_x() const {
		return config_.pos_x;
	}
	int window::get_pos_y() const {
		return config_.pos_y;
	}


	void window::update() {
		// Default implementation (can be overridden by derived classes)
	}
	void window::on_start() {
		// Default implementation (can be overridden by derived classes)
	}
	
}  // namespace bleed::core