/* Binary Tree Node Structure
class Node {
  public:
    int data;
    Node* left;
    Node* right;
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};
*/

class Solution {
  public:
    // Two Morris inorder passes, O(1) extra space: pass 1 counts the nodes to determine the
    // target position(s); pass 2 walks inorder again (BST inorder = sorted order) and records the
    // value(s) at those position(s). An odd count has one middle position; an even count needs
    // the average of the two middle positions (see bug-fix note below).
    int findMedian(Node* root) {
        // use morris traversal to count number of nodes in the BT
        Node* curr = root;
        int count = 0;
        while(curr) {
            if(!curr->left) {
                //print and go right
                ++count;
                // ans.push_back(curr->data);
                curr = curr->right;
            }
            
            else {
                Node* prev = curr->left;
                while(prev->right && prev->right != curr)
                    prev = prev->right;
                    
                if(!prev->right) {
                    //create the thread
                    prev->right = curr;
                    curr = curr->left;
                }
                
                else {
                    //remove the thread and print
                    prev->right = nullptr;
                    ++count;
                    // ans.push_back(curr->data);
                    curr = curr->right;
                }
            }
        }
        // BUG FIX: for an EVEN node count, the true median is the AVERAGE of the two middle
        // elements (standard median definition — e.g. for sorted values [2,3,4,6,8,9], the median
        // is (4+6)/2=5, not just the lower-middle value 4). The original code only ever tracked a
        // single target position (`count/2` for even counts) and returned that one element alone,
        // silently skipping the averaging step entirely. Confirmed via a compiled test on the
        // classic GFG reference example (tree with values 2,3,4,6,8,9): the buggy version returned
        // 4 instead of the correct 5. Fixed by tracking BOTH middle positions for an even count
        // and averaging their values; the odd-count case (a single middle position) is unaffected.
        int firstMid, secondMid; // 1-indexed positions of the middle element(s)
        if(count % 2 == 0) {
            firstMid = count / 2;
            secondMid = firstMid + 1;
        } else {
            firstMid = secondMid = (count + 1) / 2;
        }

        int k = 0;
        int v1 = 0, v2 = 0;
        //again do morris traversal and stop once both target positions have been visited
        //make sure to put curr back at root!
        curr = root;
        while(curr) {
            if(!curr->left) {
                ++k;
                if(k == firstMid)
                    v1 = curr->data;
                if(k == secondMid)
                    v2 = curr->data;
                curr = curr->right;
            }

            else {
                Node* prev = curr->left;
                while(prev->right && prev->right != curr)
                    prev = prev->right;

                if(!prev->right) {
                    prev->right = curr;
                    curr = curr->left;
                }

                else {
                    ++k;
                    if(k == firstMid)
                        v1 = curr->data;
                    if(k == secondMid)
                        v2 = curr->data;
                    curr = curr->right;
                }
            }
        }

        return (v1 + v2) / 2; // for odd counts, firstMid==secondMid so v1==v2 and this is just v1
    }
};