/*****************************
* Автор:   Хан Кирилл        *
* Задание: Структуры и файлы *
* Вариант: 26                *
*****************************/

#include <cctype>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Car {
  string manufacturer, model;
  double engineVolume, price;
};

string pathForComparison(string path) {
  const string currentFolder = "./";
  unsigned char symbol;

  for (size_t symbolIndex = 0; symbolIndex < path.size(); ++symbolIndex) {
    symbol = path[symbolIndex];
    path[symbolIndex] = static_cast<char>(tolower(symbol));
    if (path[symbolIndex] == '\\') {
      path[symbolIndex] = '/';
    }
  }
  while (path.find(currentFolder) == 0) {
    path.erase(0, currentFolder.size());
  }
  return path;
}

bool validName(const string& name) {
  for (size_t symbolIndex = 0; symbolIndex < name.size(); ++symbolIndex) {
    if (name[symbolIndex] < ' ' || name[symbolIndex] > '~' || name[symbolIndex] == ';') {
      return false;
    }
  }
  return name.find_first_not_of(' ') != string::npos;
}

bool parseCar(const string& line, Car& car) {
  istringstream input(line);
  char separator, extra;

  if (!getline(input, car.manufacturer, ';') || !getline(input, car.model, ';') ||
      !validName(car.manufacturer) || !validName(car.model)) {
    return false;
  }
  if (!(input >> car.engineVolume >> separator >> car.price) || separator != ';' || input >> extra) {
    return false;
  }
  return isfinite(car.engineVolume) && car.engineVolume > 0.0 &&
         isfinite(car.price) && car.price >= 0.0;
}

bool readCars(const string& path, vector<Car>& cars) {
  const int maxCount = 100;
  ifstream input(path);
  int lineNumber = 0;
  string line;
  Car car;

  if (!input) {
    cout << "ERROR input\n";
    return false;
  }
  while (getline(input, line)) {
    ++lineNumber;
    if (!line.empty() && line.back() == '\r') {
      line.erase(line.size() - 1);
    }
    if (lineNumber > maxCount || !parseCar(line, car)) {
      cout << "ERROR line " << lineNumber << "\n";
      return false;
    }
    cars.push_back(car);
  }
  if (input.bad()) {
    cout << "ERROR read\n";
    return false;
  }
  return true;
}

void printCar(ostringstream& report, const Car& car) {
  report << car.manufacturer << ";" << car.model << ";"
         << car.engineVolume << ";" << car.price << "\n";
}

string makeReport(const vector<Car>& cars, const string& manufacturer) {
  const int precision = 15;
  vector<Car> selected;
  size_t largestIndex = 0;
  double totalPrice = 0.0, averagePrice = 0.0;
  ostringstream report;

  for (size_t carIndex = 0; carIndex < cars.size(); ++carIndex) {
    if (cars[carIndex].manufacturer == manufacturer) {
      selected.push_back(cars[carIndex]);
      totalPrice += cars[carIndex].price;
    }
    if (cars[carIndex].engineVolume > cars[largestIndex].engineVolume) {
      largestIndex = carIndex;
    }
  }
  if (!isfinite(totalPrice)) {
    return "";
  }
  if (!selected.empty()) {
    averagePrice = totalPrice / static_cast<double>(selected.size());
  }

  report << setprecision(precision) << "Manufacturer: " << manufacturer << "\nCars:\n";
  if (selected.empty()) {
    report << "EMPTY\nCount: 0\nAverage price: NONE\n";
  } else {
    for (size_t carIndex = 0; carIndex < selected.size(); ++carIndex) {
      printCar(report, selected[carIndex]);
    }
    report << "Count: " << selected.size() << "\nAverage price: " << averagePrice << "\n";
  }
  report << "Largest engine (all cars):\n";
  if (cars.empty()) {
    report << "NONE\n";
  } else {
    printCar(report, cars[largestIndex]);
  }
  return report.str();
}

bool saveReport(const string& path, const string& report) {
  ofstream output(path);

  if (!output) {
    cout << "ERROR output\n";
    return false;
  }
  output << report;
  output.flush();
  output.close();
  if (!output) {
    cout << "ERROR write\n";
    return false;
  }
  cout << report;
  return true;
}

int main() {
  string inputPath, outputPath, manufacturer, report;
  vector<Car> cars;

  if (!getline(cin, inputPath) || !getline(cin, outputPath) || !getline(cin, manufacturer) ||
      inputPath.empty() || outputPath.empty()) {
    cout << "ERROR parameters\n";
    return 1;
  }
  if (pathForComparison(inputPath) == pathForComparison(outputPath)) {
    cout << "ERROR paths\n";
    return 1;
  }
  if (!validName(manufacturer)) {
    cout << "ERROR query\n";
    return 1;
  }
  if (!readCars(inputPath, cars)) {
    return 1;
  }

  report = makeReport(cars, manufacturer);
  if (report.empty()) {
    cout << "ERROR calculation\n";
    return 1;
  }

  if (!saveReport(outputPath, report)) {
    return 1;
  }
  return 0;
}
