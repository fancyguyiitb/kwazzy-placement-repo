class Node {
    public:
        int data;
        Node *left, *right;
        Node(int x) {
            data = x;
            left = right = nullptr;
        }
};

class Solution {
  public:
    bool areAnagrams(Node* root1, Node* root2) {
        //do level order traversal of both trees and check each level for anagrams
        quue<Node*> q1, q2;
        q1.push(root1);
        q2.push(root2);

        while(!q1.empty && !q2.empty()) {
            int size1 = q1.size();
            int size2 = q2.size();

            if(size1 != size2)
                return false;

            unordered_map<int, int> freq;
            for(int i=0; i < size1; i++) {
                Ndoe* n1 = q1.front();
                q1.pop();
                Node* n2 = q2.front();
                q2.pop();

                //increment the frequency of the data of the first tree and decrement the frequency of the data of the second tree
                freq[n1->data]++;
                freq[n2->data]--;

                //add left and right children of both nodes to the queue
                if(n1->left)
                    q1.push(n1->left);
                if(n1->right)
                    q1.push(n1->right);
                if(n2->left)
                    q2.push(n2->left);
                if(n2->right)
                    q2.push(n2->right);
            }

            //after each level, check if all frequencies are zero, if not return false
            for(auto &it : freq)
                if(it.second != 0)
                    return false;
        }

        //after traversing both trees, we can retturn true
        return true;
    }
};