#include <filesystem>
#include <fstream>
#include <iomanip>
#include <random>
#include <string>
#include <vector>

int main(int, char* argv[]) {
    const int N = std::stoi(argv[1]);
    // const double r = std::stod(argv[2]);
    const int d = std::stoi(argv[2]);

    std::mt19937_64 rng(std::random_device{}());
    std::uniform_real_distribution<double> uniform(0.0, 1.0);
    std::vector<std::vector<double>> points(N, std::vector<double>(d));
    for (auto& point : points) {
        for (double& coordinate : point) coordinate = uniform(rng);
    }

    std::filesystem::create_directories("points");
    const std::string suffix = "d_" + std::to_string(d) + "_N_" +
                               std::to_string(N) + ".txt";

    std::ofstream point_file("points/points_" + suffix);
    point_file << std::setprecision(17);
    for (const auto& point : points) {
        for (int k = 0; k < d; ++k) {
            if (k > 0) point_file << ' ';
            point_file << point[k];
        }
        point_file << '\n';
    }
}
