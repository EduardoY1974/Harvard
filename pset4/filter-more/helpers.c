#include "helpers.h"
#include "math.h"

#define RED 0
#define GREEN 1
#define BLUE 2

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    int grayScale = 0;

    for (int x = 0; x < height; x++)
    {
        for (int y = 0; y < width; y++)
        {
            grayScale =
                round((image[x][y].rgbtBlue + image[x][y].rgbtGreen + image[x][y].rgbtRed) / 3.0);
            image[x][y].rgbtBlue = grayScale;
            image[x][y].rgbtGreen = grayScale;
            image[x][y].rgbtRed = grayScale;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp;

    for (int x = 0; x < height; x++)
    {
        for (int y = 0; y < width / 2; y++)
        {
            temp = image[x][y];
            image[x][y] = image[x][width - y - 1];
            image[x][width - y - 1] = temp;
        }
    }
    return;
}

int blurArea(int p_x, int p_y, int height, int width, RGBTRIPLE image[height][width], int cor)
{
    int soma = 0;
    float cont = 0;
    for (int x = p_x - 1; x <= (p_x + 1); x++)
    {
        for (int y = p_y - 1; y <= (p_y + 1); y++)
        {
            if (x < 0 || y < 0 || x >= height || y >= width)
                continue;
            if (cor == RED)
            {
                soma += image[x][y].rgbtRed;
            }
            else if (cor == GREEN)
            {
                soma += image[x][y].rgbtGreen;
            }
            else
            {
                soma += image[x][y].rgbtBlue;
            }
            cont++;
        }
    }
    return round(soma / cont);
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE clone[height][width];

    for (int x = 0; x < height; x++)
    {
        for (int y = 0; y < width; y++)
        {
            clone[x][y] = image[x][y];
        }
    }

    for (int x = 0; x < height; x++)
    {
        for (int y = 0; y < width; y++)
        {
            image[x][y].rgbtRed = blurArea(x, y, height, width, clone, RED);
            image[x][y].rgbtGreen = blurArea(x, y, height, width, clone, GREEN);
            image[x][y].rgbtBlue = blurArea(x, y, height, width, clone, BLUE);
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp[height][width];

    int gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    for (int x = 0; x < height; x++)
    {
        for (int y = 0; y < width; y++)
        {
            int gxBlue = 0;
            int gyBlue = 0;
            int gxGreen = 0;
            int gyGreen = 0;
            int gxRed = 0;
            int gyRed = 0;

            for (int a = -1; a < 2; a++)
            {
                for (int b = -1; b < 2; b++)
                {
                    if (x + a < 0 || x + a > height - 1)
                        continue;
                    if (y + b < 0 || y + b > width - 1)
                        continue;

                    gxBlue += image[x + a][y + b].rgbtBlue * gx[a + 1][b + 1];
                    gyBlue += image[x + a][y + b].rgbtBlue * gy[a + 1][b + 1];
                    gxGreen += image[x + a][y + b].rgbtGreen * gx[a + 1][b + 1];
                    gyGreen += image[x + a][y + b].rgbtGreen * gy[a + 1][b + 1];
                    gxRed += image[x + a][y + b].rgbtRed * gx[a + 1][b + 1];
                    gyRed += image[x + a][y + b].rgbtRed * gy[a + 1][b + 1];
                }
            }

            int blue = round(sqrt(gxBlue * gxBlue + gyBlue * gyBlue));
            int green = round(sqrt(gxGreen * gxGreen + gyGreen * gyGreen));
            int red = round(sqrt(gxRed * gxRed + gyRed * gyRed));

            temp[x][y].rgbtBlue = (blue > 255) ? 255 : blue;
            temp[x][y].rgbtGreen = (green > 255) ? 255 : green;
            temp[x][y].rgbtRed = (red > 255) ? 255 : red;
        }
    }

    for (int x = 0; x < height; x++)
    {
        for (int y = 0; y < width; y++)
        {
            image[x][y].rgbtBlue = temp[x][y].rgbtBlue;
            image[x][y].rgbtGreen = temp[x][y].rgbtGreen;
            image[x][y].rgbtRed = temp[x][y].rgbtRed;
        }
    }
    return;
}
