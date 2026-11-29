#include "bmp.h"

// 黑白滤镜
void grayscale(int height, int width, RGBTRIPLE image[height][width]);

// 复古滤镜
void sepia(int height, int width, RGBTRIPLE image[height][width]);

// 水平翻转
void reflect(int height, int width, RGBTRIPLE image[height][width]);

// 模糊
void blur(int height, int width, RGBTRIPLE image[height][width]);
