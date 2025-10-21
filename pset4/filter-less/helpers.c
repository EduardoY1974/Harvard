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

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    // sepiaRed = .393  originalRed + .769  originalGreen + .189  originalBlue
    // sepiaGreen = .349  originalRed + .686  originalGreen + .168  originalBlue
    // sepiaBlue = .272  originalRed + .534  originalGreen + .131 * originalBlue

    for (int x = 0; x < height; x++)
    {
        for (int y = 0; y < width; y++)
        {
            int sepiaRed = round(.393 * image[x][y].rgbtRed + .769 * image[x][y].rgbtGreen +
                                 .189 * image[x][y].rgbtBlue);
            int sepiaGreen = round(.349 * image[x][y].rgbtRed + .686 * image[x][y].rgbtGreen +
                                   .168 * image[x][y].rgbtBlue);
            int sepiaBlue = round(.272 * image[x][y].rgbtRed + .534 * image[x][y].rgbtGreen +
                                  .131 * image[x][y].rgbtBlue);
            image[x][y].rgbtRed = fmin(255, sepiaRed);
            image[x][y].rgbtGreen = fmin(255, sepiaGreen);
            image[x][y].rgbtBlue = fmin(255, sepiaBlue);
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
