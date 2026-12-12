#include <iostream>
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image.h"
#include "stb_image_write.h"


int main() {
	int width = 0, height = 0;
	int channels = 0;
	unsigned char* img = stbi_load("data/test_png/test1.png",&width,&height,&channels,0);

	if (img == nullptr) {
		std::cerr << "Error: Could not load image" << std::endl;
		return 1;
	}
	std::cout << "Loaded successfully. Size: " << width << "x" << height << ", channels: " << channels << std::endl;
	int success = stbi_write_png("data/output_copy.png", width, height, channels, img, width * channels);
	if (success) {
		std::cout << "Saved copy to data/output_copy.png" << std::endl;
	}
	else std::cerr << "Error: Failed to save image." << std::endl;
	stbi_image_free(img);
	return 0;
}