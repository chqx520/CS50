#include <math.h>
#include "helpers.h"

// 黑白滤镜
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

// 水平翻转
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

// 模糊滤镜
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

// 突出边缘
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    int gx[3][3] = {
    {-1, 0, 1},
    {-2, 0, 2},
    {-1, 0, 1}
    };

    int gy[3][3] = {
        {-1, -2, -1},
        { 0,  0,  0},
        { 1,  2,  1}
    };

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
            int newRed = 0, newGreen = 0, newBlue = 0;
            int Redgx = 0, Redgy = 0, Greengx = 0, Greengy = 0, Bluegx = 0, Bluegy = 0;

            for (int s = i - 1; s <= i + 1; s++)
            {
                for (int t = j - 1; t <= j + 1; t++)
                {
                    if (s >= 0 && s < height && t >= 0 && t < width)
                    {
                        Redgx   += copy[s][t].rgbtRed   * gx[s - i + 1][t - j + 1];
                        Redgy   += copy[s][t].rgbtRed   * gy[s - i + 1][t - j + 1];
                        Greengx += copy[s][t].rgbtGreen * gx[s - i + 1][t - j + 1];
                        Greengy += copy[s][t].rgbtGreen * gy[s - i + 1][t - j + 1];
                        Bluegx  += copy[s][t].rgbtBlue  * gx[s - i + 1][t - j + 1];
                        Bluegy  += copy[s][t].rgbtBlue  * gy[s - i + 1][t - j + 1];
                    }
                }
            }

            newRed   = round(sqrt(Redgx   * Redgx   + Redgy   * Redgy));
            if (newRed   > 255)
            {
                newRed   = 255;
            }
            newGreen = round(sqrt(Greengx * Greengx + Greengy * Greengy));
            if (newGreen > 255)
            {
                newGreen = 255;
            }
            newBlue  = round(sqrt(Bluegx  * Bluegx  + Bluegy  * Bluegy));
            if (newBlue  > 255)
            {
                newBlue  = 255;
            }

            image[i][j].rgbtRed   = newRed;
            image[i][j].rgbtGreen = newGreen;
            image[i][j].rgbtBlue  = newBlue;
        }
    }



    return;
}
