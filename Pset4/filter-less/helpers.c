#include <math.h>
#include "helpers.h"

// 黑白，Red, Green, Blue的值相同时 是由黑到白，具体算法参考官方
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int sum = image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue;
            int component = round(sum / 3.0);
            image[i][j].rgbtRed   = component;
            image[i][j].rgbtGreen = component;
            image[i][j].rgbtBlue  = component;
        }
    }
    return;
}

// 复古滤镜，算法参考官方
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int sepiaRed   = round(.393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen + .189 * image[i][j].rgbtBlue);
            if (sepiaRed > 255)
            {
                sepiaRed = 255;
            }
            int sepiaGreen = round(.349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen + .168 * image[i][j].rgbtBlue);
            if (sepiaGreen > 255)
            {
                sepiaGreen = 255;
            }
            int sepiaBlue  = round(.272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen + .131 * image[i][j].rgbtBlue);
            if (sepiaBlue > 255)
            {
                sepiaBlue = 255;
            }

            image[i][j].rgbtRed   = sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtBlue  = sepiaBlue;
        }
    }
    return;
}

// 水平翻转，我用的是交换头尾的方式，注意width可能是奇数的处理
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    int middle = width % 2;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2 + middle; j++)
        {
            RGBTRIPLE temp = image[i][j];
            image[i][j] = image[i][width - 1 - j];
            image[i][width - 1 - j] = temp;
        }
    }
    return;
}

// 模糊滤镜，根据官方的算法，注意要额外复制一份图片文件，因为循环的过程会改变其他地方的值
// 即使结果差不多也是不行的，用复制的那一份copy算出来后直接存进原来的image里
// 不要改变copy，也不要用image算
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int copyRed = 0, copyGreen = 0, copyBlue = 0;
            int count = 0;
            for (int s = i - 1; s <= i + 1; s++)
            {
                for (int t = j - 1; t <= j + 1; t++)
                {
                    if (s >= 0 && s < height && t >= 0 && t < width)
                    {
                        copyRed   += copy[s][t].rgbtRed;
                        copyGreen += copy[s][t].rgbtGreen;
                        copyBlue  += copy[s][t].rgbtBlue;
                        count++;
                    }
                }
            }

            image[i][j].rgbtRed   = round((double) copyRed   / count);
            image[i][j].rgbtGreen = round((double) copyGreen / count);
            image[i][j].rgbtBlue  = round((double) copyBlue  / count);
        }
    }
    return;
}
