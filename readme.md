# Coin Detection and Quality Evaluation Application

## Overview
This project is a C++ application built with OpenCV. It is designed to detect and count coins in images, draw bounding circles around them, and evaluate the quality of the detection algorithm against a manually created ground truth dataset.

The application follows Object-Oriented Programming (OOP) principles and supports batch processing for entire folders of images. It generates visual outputs, detailed text reports, and computes standard evaluation metrics (Precision, Recall, F1-score).

## Features
- **Image Preprocessing**: Uses grayscale conversion, resizing (normalization), and median blurring to reduce noise and texture interference.
- **Coin Detection**: Utilizes the Hough Circle Transform to detect circular shapes.
- **Outlier Filtering**: Filters out false positives based on the statistical median of detected radii.
- **Batch Processing**: Processes an entire directory of images in a single run.
- **Report Generation**: Outputs detected coordinates (`x`, `y`, `radius`) into a single consolidated text file.
- **Quality Evaluation**: Compares prediction data against ground truth annotations and calculates TP, FP, FN, Precision, Recall, and F1-score.

## Project Structure
```text
coin-detector/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── CoinDetector.h
│   ├── PerformanceEvaluator.h
│   ├── ReportGenerator.h
│   ├── FileUtils.h
│   └── Types.h
├── src/
│   ├── CoinDetector.cpp
│   ├── PerformanceEvaluator.cpp
│   ├── ReportGenerator.cpp
│   └── FileUtils.cpp
└── data/
|   ├── images/               # Folder with input images (e.g., .png, .jpg)
|   ├── results/              # Output folder for predictions and marked images
|	└──coin_coordinates.txt
└── main.cpp

## Prerequisites

· C++ Compiler: Supporting C++14 or higher.
· CMake: Version 3.15 or higher.
· OpenCV: Pre-installed custom build (Version 4.x recommended).

## Build Instructions

1. Open the project folder in Visual Studio (using "Open Folder" with CMake support) or use the command line:
   ```bash
   mkdir build
   cd build
   cmake ..
   cmake --build . --config Release
   ```
2. Ensure that the OpenCV_DIR path is correctly specified in the CMakeLists.txt file.

## Usage

The application has two main modes: Detection and Evaluation.

Mode 1: Coin Detection (Batch Processing)

Processes a single image or an entire folder of images. It displays the result, saves the marked images, and generates a single predictions.txt file.

```bash
CoinDetector.exe <path_to_image_or_folder>
```

Example: CoinDetector.exe ../data/images/

Mode 2: Evaluation

Compares the generated predictions with the ground truth file. It outputs the metrics to the console.

```bash
CoinDetector.exe --evaluate <path_to_ground_truth.txt> <path_to_predictions.txt>
```

Example: CoinDetector.exe --evaluate ../data/ground_truth.txt ../data/results/predictions.txt

File Formats

Ground Truth and Prediction Format

Both the ground truth and the generated predictions use a unified text format. Each image block starts with __ followed by the image name.

```text
___coins_1
Number of coins: 3
x= 130; y= 313; radius= 38
x= 224; y= 316; radius= 48
x= 64; y= 136; radius= 61

___coins_2
Number of coins: 2
x= 150; y= 200; radius= 45
x= 310; y= 220; radius= 42
```

## Evaluation Metrics

The application calculates the following metrics:

· TP (True Positive): Correctly detected coins.
· FP (False Positive): Detected circles that are not actual coins.
· FN (False Negative): Real coins that the algorithm failed to detect.
· Precision: TP / (TP + FP) — How many detected coins are actually correct.
· Recall: TP / (TP + FN) — How many of the real coins were found.
· F1-score: Harmonic mean of Precision and Recall.


Assignment Requirements Note

According to the project requirements:

· The application achieves a detection accuracy of > 80% on the test dataset.
· The dataset is intentionally complex and contains at least one instance of an incorrect detection (either FP or FN) to prove its complexity. Detailed error analysis can be found in the Evaluation Results console output.

```