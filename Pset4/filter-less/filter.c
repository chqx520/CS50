#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>

#include "helpers.h"

/*
    这里主要考察读取文件，完成四个函数即可
    同时涉及到多文件编译
    做之前建议先认真看看其他所有源代码
*/

int main(int argc, char *argv[])
{
    // 定义可以使用的滤镜
    char *filters = "bgrs";

    // 得到滤镜的标识并检查是否正确（这里可以查getopt）
    char filter = getopt(argc, argv, filters);
    if (filter == '?')
    {
        printf("Invalid filter.\n");
        return 1;
    }

    // 确保只选择了一个滤镜
    if (getopt(argc, argv, filters) != -1)
    {
        printf("Only one filter allowed.\n");
        return 2;
    }

    // 确保命令正确
    if (argc != optind + 2)
    {
        printf("Usage: ./filter [flag] infile outfile\n");
        return 3;
    }

    // 记录图片文件名
    char *infile = argv[optind];
    char *outfile = argv[optind + 1];

    // 打开输入文件
    FILE *inptr = fopen(infile, "r");
    if (inptr == NULL)
    {
        printf("Could not open %s.\n", infile);
        return 4;
    }

    // 打开输出文件
    FILE *outptr = fopen(outfile, "w");
    if (outptr == NULL)
    {
        fclose(inptr);
        printf("Could not create %s.\n", outfile);
        return 5;
    }

    // 读取头文件1
    BITMAPFILEHEADER bf;
    fread(&bf, sizeof(BITMAPFILEHEADER), 1, inptr);

    // 读取头文件2
    BITMAPINFOHEADER bi;
    fread(&bi, sizeof(BITMAPINFOHEADER), 1, inptr);

    // 确认图片文件格式，可以去了解BMP文件头的内容
    if (bf.bfType != 0x4d42 || bf.bfOffBits != 54 || bi.biSize != 40 ||
        bi.biBitCount != 24 || bi.biCompression != 0)
    {
        fclose(outptr);
        fclose(inptr);
        printf("Unsupported file format.\n");
        return 6;
    }

    // 文件尺寸
    int height = abs(bi.biHeight);
    int width = bi.biWidth;

    // 为要输出的图片分配内存
    RGBTRIPLE(*image)[width] = calloc(height, width * sizeof(RGBTRIPLE));
    if (image == NULL)
    {
        printf("Not enough memory to store image.\n");
        fclose(outptr);
        fclose(inptr);
        return 7;
    }

    // 计算每一行的填充数，跟文件格式有关
    int padding = (4 - (width * sizeof(RGBTRIPLE)) % 4) % 4;

    // 遍历每一行
    for (int i = 0; i < height; i++)
    {
        // 读进像素数组
        fread(image[i], sizeof(RGBTRIPLE), width, inptr);

        // 跳过填充段
        fseek(inptr, padding, SEEK_CUR);
    }

    // 使用滤镜
    switch (filter)
    {
        // Blur
        case 'b':
            blur(height, width, image);
            break;

        // Grayscale
        case 'g':
            grayscale(height, width, image);
            break;

        // Reflection
        case 'r':
            reflect(height, width, image);
            break;

        // Sepia
        case 's':
            sepia(height, width, image);
            break;
    }

    // 写入文件头
    fwrite(&bf, sizeof(BITMAPFILEHEADER), 1, outptr);
    fwrite(&bi, sizeof(BITMAPINFOHEADER), 1, outptr);

    // 写入过滤后的像素
    for (int i = 0; i < height; i++)
    {
        // 写入每一行
        fwrite(image[i], sizeof(RGBTRIPLE), width, outptr);

        // 写入每一行的填充
        for (int k = 0; k < padding; k++)
        {
            fputc(0x00, outptr);
        }
    }

    // 释放内存
    free(image);

    // 关闭文件
    fclose(inptr);
    fclose(outptr);
    return 0;
}
