# CareerCompass – Student Career Recommendation System

CareerCompass is a mini project that helps students explore suitable career paths using aptitude, interests, and technical skills.

## Project contents

- `index.html` – browser-based frontend prototype.
- `careercompass.cpp` – C++98 console application containing the rule-based career recommendation system.
- `CareerCompass_Project_Report.pdf` – mini project report.

## Run the website prototype

1. Download or clone this repository.
2. Open `index.html` in a web browser.

The website is a frontend demonstration with sample recommendation rules. It is **not connected** to the C++ program.

## Run the C++ console application

Compile with a C++ compiler that supports C++98:

```bash
g++ -std=c++98 careercompass.cpp -o careercompass
```

Run on Linux/macOS:

```bash
./careercompass
```

On Windows (MinGW):

```bash
g++ -std=c++98 careercompass.cpp -o careercompass.exe
careercompass.exe
```

The program uses the C++ standard library and saves generated analysis to `career_report.txt` in the working directory.

## Main features in the C++ program

- Student aptitude, interest, and skill inputs
- Ranking of the top three career matches
- Current Fit and Potential Fit scores
- Explanation and skill-gap roadmap
- What-if skill simulator
- Demo student profiles
- Text report generation

## Note

The HTML prototype and C++ console program are two separate demonstrations of the project. The HTML page does not execute or call the C++ source code.
