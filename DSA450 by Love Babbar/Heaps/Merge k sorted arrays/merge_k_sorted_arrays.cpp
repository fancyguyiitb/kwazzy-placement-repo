//create a node class to store the data, row, and column of the element
class Node {
    public:
      int data;
      int row;
      int col;
      Node(int data, int row, int col) {
        this->data = data;
        this->row = row;
        this->col = col;
      }
};
class Compare {
    public:
      bool operator()(Node a, Node b) {
        return a.data > b.data;
      }
};
class Solution {
    public:
      vector<int> mergeArrays(vector<vector<int>> &mat) {
          //create a min heap and add first element of all arrays into it
          priority_queue<Node, vector<Node>, Compare> pq;

          for(int i=0; i < mat.size(); i++) {
            if(mat[i].size() > 0) {
                pq.push(Node(mat[i][0], i, 0));
            }
          }

          //while the heap is not empty, pop the smallest element and add it to the result
          vector<int> ans;

          while(!pq.empty()) {
            auto top = pq.top();
            pq.pop();

            //add the data to the result
            ans.push_back(top.data);

            //if the next element of the array is not out of bounds, add it to the heap
            if(top.col + 1 < mat[top.row].size()) {
                pq.push(
                    Node(
                        mat[top.row][top.col + 1],
                        top.row,
                        top.col + 1
                    )
                );
            }
          }

          return ans;
      }
  };