#pragma once

#include <string>

namespace bleed::core {
	struct window_config {
		std::string title;
		int width;
		int height;
		bool resizable;
		bool fullscreen;
		int pos_x;
		int pos_y;
	};

	class window {
	public:
		explicit window(const window_config& config) : config_(config) {}

		std::string get_title() const;

		int get_width() const;
		int get_height() const;

		bool resizable() const;
		bool fullscreen() const;

		int get_pos_x() const;
		int get_pos_y() const;


		virtual ~window() = default;
		virtual void poll_events() = 0;
		virtual void update();
		virtual void on_start();
	private:
		window_config config_;
	};
}