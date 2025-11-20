#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

#include "../include/ofApp.hpp"
#include "ofMain.h"

const std::regex r_pos =
    std::regex(R"(\((\d+),(\d+),?([XY]{1}_[A-Z]{4,5})?\),)");

bool load_solution(const std::string& filename, const Graph& G, Solution& out)
{
  auto solution_file = std::ifstream(filename);
  if (!solution_file) {
    std::cout << "Failed to load solution file: " << filename << std::endl;
    return false;
  }

  std::string line;
  std::smatch m;
  while (getline(solution_file, line)) {
    if (line.find(":(") == std::string::npos) continue;

    auto iter = line.cbegin();
    Config c;
    while (iter < line.cend()) {
      auto search_end = std::min(iter + 128, line.cend());
      if (std::regex_search(iter, search_end, m, r_pos)) {
        auto x = std::stoi(m[1].str());
        auto y = std::stoi(m[2].str());
        Orientation o = Orientation::NONE;
        if (m[3].matched) {
          o = Orientation::from_string(m[3].str());
        }
        c.push_back(Pose(G.U[G.width * y + x], o));
        iter += m[0].length();
      } else {
        break;
      }
    }
    if (!c.empty()) out.push_back(c);
  }
  solution_file.close();
  return !out.empty();
}

int main(int argc, char* argv[])
{
  if (argc < 3) {
    std::cout << "Usage: mapf-visualizer-lifelong <map> <plan1> [plan2 ...] "
                 "[--capture-only]\n";
    return 0;
  }

  // arguments
  std::string map_file = argv[1];
  bool capture_only = false;
  std::vector<std::string> plan_files;
  for (int i = 2; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "--capture-only") {
      capture_only = true;
      continue;
    }
    plan_files.push_back(arg);
  }
  if (plan_files.empty()) {
    std::cout << "Please specify at least one plan file." << std::endl;
    return 0;
  }

  // load graph
  Graph G(map_file.data());

  // load plans
  std::vector<Episode> episodes;
  int expected_agents = -1;
  for (const auto& plan : plan_files) {
    Solution sol;
    if (!load_solution(plan, G, sol)) continue;
    if (sol.empty()) continue;

    if (expected_agents == -1) {
      expected_agents = static_cast<int>(sol.front().size());
    } else if (static_cast<int>(sol.front().size()) != expected_agents) {
      std::cout << "Skip " << plan << " because agent count does not match."
                << std::endl;
      continue;
    }

    Episode ep;
    ep.T = static_cast<int>(sol.size()) - 1;
    ep.goals = sol.back();
    ep.solution = std::move(sol);
    ep.label = plan;
    episodes.push_back(std::move(ep));
  }

  if (episodes.empty()) {
    std::cout << "No valid plan loaded." << std::endl;
    return 0;
  }

  // visualize
  ofSetupOpenGL(100, 100, OF_WINDOW);
  ofRunApp(
      new LifelongApp(&G, std::move(episodes), capture_only));
  return 0;
}
