#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;
void dfs(vector<vector<int>>& graph, int node, vector<int>& colors, int* color_cnt,
         int curr_color) {
	colors[node] = curr_color;
	color_cnt[curr_color]++;
	for (int neighbor : graph[node]) {
		if (colors[neighbor] == -1) {
			dfs(graph, neighbor, colors, color_cnt, curr_color ^ 1);
		}
	}
}
pair<int, int> find_b_school_students(int N, vector<pair<int, int>>& connections) {
	vector<vector<int>> graph(N + 1);
	for (const auto& connection : connections) {
		graph[connection.first].push_back(connection.second);
		graph[connection.second].push_back(connection.first);
	}
	vector<int> colors(N + 1, -1);
	int min_ans = 0;
	for (int i = 1; i <= N; ++i) {
		if (colors[i] == -1) {
			int color_cnt[2] = {0, 0};
			dfs(graph, i, colors, color_cnt, 0);
			min_ans += min(color_cnt[0], color_cnt[1]);
		}
	}
	return make_pair(min_ans, N - min_ans);
}
int main() {
	int N, M;
	cin >> N >> M;
	vector<pair<int, int>> connections(M);
	for (int i = 0; i < M; ++i) {
		cin >> connections[i].first >> connections[i].second;
	}
	pair<int, int> b_students = find_b_school_students(N, connections);
	cout << b_students.first << " " << b_students.second << endl;
	return 0;
}
