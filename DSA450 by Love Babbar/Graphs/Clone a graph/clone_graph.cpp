/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/
#include <bits/stdc++.h>
class Solution {
public:
    Node* cloneGraph(Node* node) {
        //base case:
        if(!node)
            return nullptr;
        //create a map to store the mapping of original node to cloned node
        unordered_map<Node*, Node*> mp;
        //create a queue for bfs
        queue<Node*> q;
        //push the first node in the queue
        q.push(node);
        //create a new node for the first node and store it in the map
        mp[node] = new Node(node->val);

        //bfs to populate the map with all the nodes and their corresponding cloned nodes
        while(!q.empty()) {
            Node* front = q.front();
            q.pop();

            //for every neighbor of the current node, check if it is already cloned or not
            for(auto neighbor : front->neighbors) {
                //if neighbor not cloned, create a new node and put into hashmap
                if(mp.find(neighbor) == mp.end()) {
                    mp[neighbor] = new Node(neighbor->val);
                    q.push(neighbor);
                }
                //add the cloned neighbor to the neighbors of the cloned node
                mp[front]->neighbors.push_back(mp[neighbor]);
            }
        }
        return mp[node];
    }
};