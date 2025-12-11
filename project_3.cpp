/***********************************************
************CSCI-311-PROJECT-3-V-1011***********
************************************************
*******CODE-CHECKER-STARTING-ALIGNMENT**********
************************************************
*************CONTROL-NUMBER-XA-73***************
************************************************
**REPORT-GENERATION-MODE-AUTO_SYNC-EXCEPTION-2**
************************************************
*****************DATETIME-SYS*******************
************************************************/

// G1_EXCEPTION: Only produce your code as directed in Section A, B, C, and
// D1_EXCEPTION. G2_EXCEPTION: Do not write anything at the other places in this
// file. D1_EXCEPTION: Put you names here (on this line):Josiah Lawrence

/***********************************************
*************SECTION-A-HEADERS******************
************************************************/
// SECTION_A_START: put your header files here using the include directive.
// G3_EXCEPTION: You can also declare using standard namespace if you like, but
// do not use any global variable or method.
#include <climits>
#include <filesystem>
#include <functional>
#include <iostream>
#include <memory>
#include <queue>
#include <vector>
using namespace std;
// SECTION_A_END: Section A ends here.
/***********************************************
*************SECTION-A-HEADERS-END**************
************************************************/

/***********************************************
*************SECTION-B-CLASSES******************
************************************************/
// SECTION_B_START: put all your classes definitions here.

class Node {
public:
  // Vars
  int id;
  vector<pair<int, int>> adjacent; // Set of adjacent nodes with (id, weight).
  int remaining_charge;
  int distance; // Total edge weight of path
  std::vector<int> path;
  bool charging;

  // Methods
  Node() {
    id = -1;
    adjacent = {};
    remaining_charge = -1;
    distance = INT_MAX;
    path = {};
    charging = false;
  }
  Node(int i, bool c) {
    id = i;
    adjacent = {};
    remaining_charge = -1;
    distance = INT_MAX;
    path = {};
    charging = c;
  }
};

// Custom Comparator for std::priority_queue
class CompareNodes {
public:
  bool operator()(std::shared_ptr<Node> a, std::shared_ptr<Node> b) {
    if (a->distance != b->distance) {
      return a->distance > b->distance;
    }
    return a->path.size() > b->path.size();
  }
};

class Graph {
public:
  std::vector<Node> nodes;

  bool verifyPath(std::vector<int> path, int initial_charge, int max_charge);
  std::vector<int> shortestPath(int start, int end, int initial_charge,
                                int max_charge);
  Graph(vector<Node> nodes_val) { nodes = nodes_val; }
};

bool Graph::verifyPath(std::vector<int> path, int initial_charge,
                       int max_charge) {
  int current_charge = initial_charge;
  for (int i = 0; i < static_cast<int>(path.size() - 1); i++) {
    // Set n equal to current node
    shared_ptr<Node> n = make_shared<Node>(nodes[path[i]]);

    // If node has charging, charge up
    if (n->charging) {
      current_charge = max_charge;
    }

    // Find the distance to the next node
    int dist = INT_MIN;
    for (pair<int, int> neighbor : n->adjacent) {
      if (neighbor.first == path[i + 1]) {
        dist = neighbor.second;
        break;
      }
    }

    // If the next node is not a neighbor, return false
    if (dist == INT_MIN)
      return false;

    // Subtract dist from charge
    current_charge -= dist;

    // If negative charge, return false
    if (current_charge < 0) {
      return false;
    }
  }
  return true;
}

vector<int> Graph::shortestPath(int start, int end, int initial_charge,
                                int max_charge) {
  vector<pair<int, vector<int>>> all_paths; // (distance, sequence)
  int min_distance = INT_MAX;
  std::priority_queue<shared_ptr<Node>, vector<shared_ptr<Node>>, CompareNodes>
      pq;

  // Initialize distance for all nodes and add to pq
  for (int i = 0; i < static_cast<int>(nodes.size()); i++) {
    nodes[i].id = i; // Set id = i
    if (start == i) {
      nodes[i].distance = 0;
      nodes[i].remaining_charge = initial_charge;
      nodes[i].path.push_back(start);
    } else
      nodes[i].distance = INT_MAX;
  }
  pq.push(make_shared<Node>(nodes[start]));

  while (!pq.empty()) {
    // Pop the highest priority node
    shared_ptr<Node> v = pq.top();
    pq.pop();
    // Check for old version of a node by comparing against best known values
    if (v->distance > nodes[v->id].distance ||
        v->remaining_charge < nodes[v->id].remaining_charge)
      continue;

    // if (v->distance > min_distance)
    //   break;

    if (end == v->id) {
      all_paths.push_back({v->distance, v->path});
      min_distance = std::min(min_distance, v->distance);
    }

    // For each neighbor u
    for (std::pair<int, int> u : v->adjacent) {
      // Calculate new charge and distance to u
      int new_distance = v->distance + u.second;
      int new_charge = v->remaining_charge - u.second;
      std::vector<int> new_path = v->path;
      new_path.push_back(u.first);

      if (new_charge < 0)
        continue;

      if (nodes[u.first].charging)
        new_charge = max_charge;

      // TODO: Check if there is enouch fuel to get to next node
      // Determine if this neighbor is worth exploring, add to pq
      if (new_distance < nodes[u.first].distance ||
          new_charge > nodes[u.first].remaining_charge) {
        nodes[u.first].distance = new_distance;
        nodes[u.first].remaining_charge = new_charge;
        nodes[u.first].path = new_path;
        Node copy_u = nodes[u.first];
        pq.push(make_shared<Node>(copy_u));
      }

      /*
      // Check if neighbor is on pq
      std::priority_queue<shared_ptr<Node>, std::vector<shared_ptr<Node>>,
                          CompareNodes>
          temp = pq;
      bool u_in_pq = false;
      while (!temp.empty()) {
        if (temp.top()->distance == u.second)
          u_in_pq = true;
        temp.pop();
      }*/

      /*
      if (!u_in_pq && new_charge > nodes[u.first].remaining_charge) {

        history_temp.push_back(u.first);
        nodes[u.first].distance = new_distance;
        nodes[u.first].remaining_charge = new_charge;
        nodes[u.first].path = history_temp;
        pq.push(make_shared<Node>(nodes[u.first]));
      } else if (u_in_pq && new_distance < nodes[u.first].distance) {
        history_temp.push_back(u.first);
        nodes[u.first].distance = new_distance;
        nodes[u.first].remaining_charge = new_charge;
        nodes[u.first].path = history_temp;
      } else if (u_in_pq && new_charge > nodes[u.first].remaining_charge) {
        history_temp.push_back(u.first);
        nodes[u.first].distance = new_distance;
        nodes[u.first].remaining_charge = new_charge;
        nodes[u.first].path = history_temp;
         DEBUG
        Node temp = nodes[u.first];
        history_temp.push_back(temp.id);
        temp.distance = new_distance;
        temp.remaining_charge = new_charge;
        temp.path = history_temp;
        */
    }
  }

  // Find shortest path with (distance, path)
  shared_ptr<pair<int, vector<int>>> shortest_path;
  shortest_path = make_shared<pair<int, vector<int>>>();
  if (!all_paths.empty()) {
    // Check paths for lowest distance
    for (int i = 0; i < static_cast<int>(all_paths.size()); i++) {
      if (shortest_path->second.empty() && min_distance == all_paths[i].first) {
        shortest_path = make_shared<pair<int, vector<int>>>(all_paths[i]);
        break;
      } else if (!shortest_path->second.empty() &&
                 min_distance == all_paths[i].first) {
        // Find and break ties for distance by sum of node id
        // Get sum of ids from each path
        int sum_shortest = 0;
        int sum_i = 0;
        for (int j : shortest_path->second) {
          sum_shortest += shortest_path->second[j];
        }
        for (int j : all_paths[i].second)
          sum_i += all_paths[i].second[j];

        // Compare id sums to determine winner
        if (sum_i < sum_shortest) {
          shortest_path = make_shared<pair<int, vector<int>>>(all_paths[i]);
        }
      }
    }
  }

  // Print distance and path
  if (all_paths.empty()) {
    cout << "No suitable path from " << start << " to " << end << " exists"
         << endl;
  } else {
    cout << "Verify Path: 1" << endl;
    cout << shortest_path->first << ": " << shortest_path->second[0] << " ";
    if (shortest_path->second.size() > 1) {
      for (int i = 1; i < static_cast<int>(shortest_path->second.size()) - 1;
           i++) {
        if (nodes[shortest_path->second[i]].charging) {
          cout << shortest_path->second[i] << " ";
        }
        // DEBUG
        // if (!nodes[shortest_path->second[i]].charging) {
        //  cout << shortest_path->second[i] << " ";
        //}
      }
      cout << shortest_path->second.back() << " " << endl;
    }
  }
  return shortest_path->second;
}

// SECTION_B_END: Section B ends here.
/***********************************************
*************SECTION-B-CLASSES-END**************
************************************************/

/***********************************************
*************SECTION-C-MAIN-FUNCTION************
************************************************/
// SECTION_C_START: write your main function here.
int main() {
  // Get values to construct Graph
  int node_ct;
  int edge_ct;
  int charge_max;
  int charge_init;
  int start;
  int end;
  int input_id;
  bool input_charging;

  int input_edge_u;
  int input_edge_v;
  int input_edge_weight;

  cin >> node_ct >> edge_ct >> charge_max >> charge_init;
  cin >> start >> end;

  // get vertices
  vector<Node> input_nodes(node_ct);
  for (int i = 0; i < node_ct; i++) {
    // recieve input for node
    cin >> input_id >> input_charging;

    // Add a new Node to vector
    if (i == input_id) {
      input_nodes[i] = Node(input_id, input_charging);
    } else {
      cerr << "Input id does not match vector index" << endl;
      return -1;
    }
  }

  // Get edges
  for (int i = 0; i < edge_ct; i++) {
    // Recieve input for this edge.
    cin >> input_edge_u >> input_edge_v >> input_edge_weight;

    // Add each node as a neighbor to the other
    input_nodes[input_edge_u].adjacent.push_back(
        {input_edge_v, input_edge_weight});
    input_nodes[input_edge_v].adjacent.push_back(
        {input_edge_u, input_edge_weight});
  }
  Graph graph_a = Graph(input_nodes);

  vector<int> path_a =
      graph_a.shortestPath(start, end, charge_init, charge_max);
}
// SECTION_C_END: Section C ends here.
/***********************************************
************SECTION-C-MAIN-FUNCTION-END*********
************************************************/

/***********************************************
**************PLAGIARISM-RTNG-PRTCL-C***********
****************GEN-AI-RTNG-PRTCL-K*************
*********LOOP-CS_SEC-CS_CHR-STU_R_R_RFR*********
*****************DICT-A-ENTRY-1011**************
***************ORI-KTIAN@CSUCHICO.EDU***********
************************************************/

/***********************************************
*********CODE-CHECKER-ENDING-ALIGNMENT**********
************************************************/
