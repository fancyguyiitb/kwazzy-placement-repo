/* Linked List Node Structure
class Node {
  public:
    int data;
    Node* next;
    Node(int x){
        data = x;
        next = nullptr;
    }
};
*/
class Solution {
    public:
      Node* mergeKLists(vector<Node*>& arr) {
          //create a min heap and add first node of all LLs into it
          priority_queue<pair<int, Node*>, vector<pair<int, Node*>>, greater<pair<int, Node*>>> pq;
          
          for(auto list : arr) {
              if(list)
                  pq.push({
                      list->data,
                      list
                  });
          }
          
          Node* dummy = new Node(-1);
          Node* tail = dummy;
          
          while(!pq.empty()) {
              auto [el, pntr] = pq.top();
              pq.pop();
              
              tail->next = pntr;
              tail = tail->next;
              
              if(pntr->next)
                  pq.push({
                      pntr->next->data,
                      pntr->next
                  });
          }
          
          return dummy->next;
      }
  };