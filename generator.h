// this file will house all of the map genorating
// including the randomness

#pragma once
#include "structures.h"

using namespace std;

// might not be needed
int randomNum(int min, int max) {
	// these need to be used to make random numbers 
	random_device device;
	uniform_int_distribution<int> space(min, max); // the range in which are numbers need to be
	return space(device);
}

void DepthFirstSearch(GraphList& m, int position, stack<int> s) {

	// mark down that we have visited the current node
	m.SetVisited(position);

	// need to check that there are any neighboring edges to go to 
	// right, left, down, up
	int right = 1;
	int left = -1;
	int down = m.getSize();
	int up = -1 * m.getSize();
	vector <int> choices;
	choices.clear();
	
	if (position > m.getSize() && not m.getVisited(position + up)) {
		choices.push_back(up);
	}
	if (position < (m.getSize() * (m.getSize() - 1)) && not m.getVisited(position + down)) {
		choices.push_back(down);
	}
	if (position % m.getSize() != 0 && not m.getVisited(position + left)) {
		choices.push_back(left);
	}
	if (position % m.getSize() != m.getSize() - 1 && not m.getVisited(position + right)) {
		choices.push_back(right);
	}
	if (choices.size() == 0) {
		if (s.size() == 0)
		{
			return;
		}
		int pos = s.top();
		s.pop();
		DepthFirstSearch(m, pos, s);
	}
	else {
		// what do we do if there are valid moves from the current spot
		s.push(position);
		int dir = choices[randomNum(0, choices.size()-1)];
		m.addUndirectedEdge(position, position + dir);
		DepthFirstSearch(m, position + dir, s);
	}
}

void showVector(vector<int> vec, int n) {
	for (int i = 0; i < vec.size(); i++) {
		if (i % (2 * n + 1) == 0) {
			cout << endl;
		}
		cout << vec[i] << ' ';
	}
	cout << endl;
}

// for now this is just going in random directions
// eventually want to make it use depth first search
void makeMap(GraphList& m) {	
	// get a random starting position 
	int truSize = m.getSize() * m.getSize();
	int start = randomNum(0, truSize); // position we want to start at
	stack <int> s;

	// we should call depth first search now
	DepthFirstSearch(m, start, s);

	//cout << endl << "Done filling" << endl;
}

// this function will take the map we made and turn it into an array 
// that can be used as the 2d perspective of the maze
void fillArray(GraphList& m, vector <int>& a) {

	int row = 0;
	int col = 0;
	int len = ((2 * m.getSize()) - 1);
	//cout << endl << "m.size = " << m.getSize() << " len = " << len << endl;

	// make the spot that coorosponds to this key on the vector 0
	for (int num1 = 0; num1 < m.getSize(); num1++)
	{
		col = 0;
		for (int num2 = 0; num2 < m.getSize(); num2++) {
			a[row + col] = 0;
			col += 2;
		}
		row += len * 2;
	}

	// make the edges that connect locations 0
	for (auto key : m.getMap()) {
		
		row = 0;
		int curVal = key.first;
		while (curVal >= m.getSize()) {
			row += 1;
			curVal -= m.getSize();
		}

		for (auto dir : key.second) {
			int pos = -1;
			if (dir == key.first + 1) {
				pos = (2 * row * len) + 2 * (key.first % m.getSize()) + 1;
				a[pos] = 0;
			}
			if (dir == key.first - 1) {
				pos = (2 * row * len) + 2 * (key.first % m.getSize()) - 1;
				a[pos] = 0;
			}
			if (dir == key.first + m.getSize()) {
				pos = (2 * row * len) + 2 * (key.first % m.getSize()) + len;
				a[pos] = 0;
			}
			if (dir == key.first - m.getSize()) {
				pos = (2 * row * len) + 2 * (key.first % m.getSize()) - len;
				a[pos] = 0;
			}
			//cout << endl << "Key " << key.first << " Dir " << dir << " Pos " << pos;
		}
	}
}

void addBoarder(vector<int>& a, vector<int>& b, int len) {
	// we just want to put the values from a into b
	int cur = 0;
	for (int i = 0; i < b.size(); i++) {
		if (i%len == 0 or i%len == len-1 or i>=len*(len-1) or i<len) {
			continue;
		}
		b[i] = a[cur];
		cur++;
	}
	//end
	b[b.size() - 1] = 2;
	b[b.size() - 2] = 2;
	b[b.size() - len - 1] = 2;
}