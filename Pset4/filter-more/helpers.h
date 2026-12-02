#include "bmp.h"

// 黑白滤镜
void grayscale(int height, int width, RGBTRIPLE image[height][width]);

// 水平翻转
void reflect(int height, int width, RGBTRIPLE image[height][width]);

// 边缘滤镜（看起来很高级啊）
void edges(int height, int width, RGBTRIPLE image[height][width]);

// 模糊滤镜
void blur(int height, int width, RGBTRIPLE image[height][width]);

