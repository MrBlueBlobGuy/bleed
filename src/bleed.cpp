#include <bleed.h>
#include <iostream>

int WinMain(){
	bleed::core::main_window window_ = bleed::core::main_window({
			"Hello World Window",
			800,
			450,
			true,
			false, 
			0,
			0
		});
}