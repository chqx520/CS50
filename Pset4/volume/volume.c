#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

/*
    这里考察基本关于读取文件的函数
    不懂的地方查阅函数作用即可
*/

// .wav文件开头大小
int HEADER_SIZE = 44;

int main(int argc, char *argv[])
{
    // 检查命令行输入
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // 打开文件和决定系数
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    float factor = atof(argv[3]);

    // 把文件开头复制给output
    uint8_t header[HEADER_SIZE];
    fread(header, 1, HEADER_SIZE, input);
    fwrite(header, 1, HEADER_SIZE, output);

    // 把从input读到的数据更新给output
    int16_t buffer;
    while (fread(&buffer, sizeof(int16_t), 1, input))
    {
        buffer *= factor;
        fwrite(&buffer, sizeof(int16_t), 1, output);
    }

    // 关闭文件
    fclose(input);
    fclose(output);

    return 0;
}
