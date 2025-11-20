#pragma once

#include "graph.hpp"
#include "param.hpp"
#include "ofMain.h"
#include "ofxGui.h"
#include <string>
#include <vector>

struct Episode {
  Solution solution;
  Config goals;
  int T;
  std::string label;
};

class LifelongApp : public ofBaseApp
{
public:
  LifelongApp(Graph* graph, std::vector<Episode>&& episodes,
              bool capture_only = false);

  void setup() override;
  void update() override;
  void draw() override;

  void keyPressed(int key) override;
  void keyReleased(int key) override;
  void mouseMoved(int x, int y) override;
  void mouseDragged(int x, int y, int button) override;
  void mousePressed(int x, int y, int button) override;
  void mouseReleased(int x, int y, int button) override;
  void mouseEntered(int x, int y) override;
  void mouseExited(int x, int y) override;
  void windowResized(int w, int h) override;
  void dragEvent(ofDragInfo dragInfo) override;
  void gotMessage(ofMessage msg) override;

private:
  Graph* G;
  std::vector<Episode> episodes;
  int episode_idx;

  const int N;  // number of agents
  int T;        // makespan for current episode
  Config goals; // current episode goals
  const Solution* P; // pointer to current solution

  // size
  const int scale;
  const float agent_rad;
  const float goal_rad;
  const int font_size;

  // flags
  bool flg_capture_only;
  bool flg_autoplay;
  bool flg_loop;
  bool flg_goal;
  bool flg_font;
  bool flg_snapshot;
  bool flg_zoomout;
  bool flg_zoomin;
  bool flg_grid;

  enum struct LINE_MODE { STRAIGHT, PATH, NONE, NUM };
  LINE_MODE line_mode;

  // font
  ofTrueTypeFont font;

  // gui
  ofxFloatSlider timestep_slider;
  ofxFloatSlider speed_slider;
  ofxLabel episode_label;
  ofxPanel gui;

  // camera
  ofEasyCam cam;

  void setEpisode(int idx, bool reset_time = true);
  void nextEpisode();
  void prevEpisode();
  void updateEpisodeLabel();
};
