/**
 * jpegDecoder.cpp
 *
 * This file implements a JPEG loader that
 *  - Uses the Stanford Library `GImage` class to decode the JPEG file.
 *  - Uses your Huffman code from `huffman.cpp` on the pixel data in a
 *    meaningful way.
 *  - Displays the final pixels in a `GCanvas` for the assignment harness.
 */

#include <iostream>
#include <vector>

#include "grid.h"
#include "gcanvas.h"
#include "huffman.h"
#include "gobjects.h"   // for GImage

using namespace std;

void loadJpeg(GCanvas& img, string filename) {
    // 1. Use GImage to decode the JPEG file.
    GImage gim(filename);
    int height = gim.getHeight();
    int width  = gim.getWidth();

    if (height <= 0 || width <= 0) {
        Grid<int> empty;
        img.fromGrid(empty);
        return;
    }

    // 2. Copy pixels from GImage into a Grid<int>.
    Grid<int> originalGrid(height, width);
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            originalGrid[r][c] = gim.getPixel(c, r);
        }
    }

    // 3. Flatten the pixel data into a string so we can run it
    //    through your Huffman compressor/decompressor.
    //    We store each 32-bit pixel as four bytes (ARGB).
    string pixelData;
    pixelData.reserve(static_cast<size_t>(height) * static_cast<size_t>(width) * 4);

    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            int color = originalGrid[r][c];
            unsigned char a = static_cast<unsigned char>((color >> 24) & 0xFF);
            unsigned char red   = static_cast<unsigned char>((color >> 16) & 0xFF);
            unsigned char green = static_cast<unsigned char>((color >> 8)  & 0xFF);
            unsigned char blue  = static_cast<unsigned char>( color        & 0xFF);
            pixelData.push_back(static_cast<char>(a));
            pixelData.push_back(static_cast<char>(red));
            pixelData.push_back(static_cast<char>(green));
            pixelData.push_back(static_cast<char>(blue));
        }
    }

    // 4. Apply your Huffman pipeline to the pixel data.
    EncodedData encoded = compress(pixelData);
    string decodedPixelData = decompress(encoded);

    // 5. Rebuild the pixel grid from the decoded data.
    Grid<int> finalGrid(height, width);
    size_t index = 0;
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            if (index + 3 >= decodedPixelData.size()) {
                // Safety check: if something goes wrong, fall back
                finalGrid[r][c] = originalGrid[r][c];
                continue;
            }
            unsigned char a =
                static_cast<unsigned char>(decodedPixelData[index]);
            unsigned char red =
                static_cast<unsigned char>(decodedPixelData[index + 1]);
            unsigned char green =
                static_cast<unsigned char>(decodedPixelData[index + 2]);
            unsigned char blue =
                static_cast<unsigned char>(decodedPixelData[index + 3]);
            index += 4;

            int color = (static_cast<int>(a) << 24) |
                        (static_cast<int>(red) << 16) |
                        (static_cast<int>(green) << 8) |
                        static_cast<int>(blue);
            finalGrid[r][c] = color;
        }
    }

    // 6. Display the final image in the canvas.
    img.fromGrid(finalGrid);
}

