class LRUCache {
    struct Node {
        public: 
        int key;
        int data;
        Node* prev;
        Node* next;

        Node(int key, int data) {
            this->key = key;
            this->data = data;
            this->prev = NULL;
            this->next = NULL;
        }
    };
    
    int capacity;
    //<key, address of the node>
    unordered_map<int, Node*> mp;
    Node* head, *tail;
  public:

    //constructor
    LRUCache(int cap) {
        this->capacity = cap;
        //create head and tail nodes
        head = new Node(-1, -1);
        tail = new Node(-1, -1);
        head->next = tail;
        tail->prev = head;
    }
    
    void deleteNode(Node* nodeToDelete) {
        Node* prevNode = nodeToDelete->prev;
        Node* nextNode = nodeToDelete->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
    }

    void addNode(Node* nodeToAdd) {
        Node* headNext = head->next;
        nodeToAdd->next = headNext;
        headNext->prev = nodeToAdd;
        head->next = nodeToAdd;
        nodeToAdd->prev = head;
    }

    int get(int key) {
        //check if key is present in the map
        if(mp.find(key) != mp.end()) {
            int ans = mp[key]->data;

            //remove node from DLL, but don't delete it entirely
            deleteNode(mp[key]);

            //add node to the front of the DLL
            addNode(mp[key]);

            return ans;
        }

        return -1;
    }


    void put(int key, int value) {
        // if key is present in the map
        if(mp.find(key) != mp.end()) {
            //update the value of the current key
            mp[key]->data = value;

            //shift this node to the front of the DLL
            Node* nodeToShift = mp[key];
            deleteNode(nodeToShift);
            addNode(nodeToShift);
        }

        //else, if not present
        else {
            if(mp.size() == capacity) {
                //remove the previous node of tail and from the map
                Node* nodeToDelete = tail->prev;
                mp.erase(nodeToDelete->key);
                deleteNode(nodeToDelete);
                delete nodeToDelete;
            }

            //create new node and add to the map and DLL
            Node* newNode = new Node(key, value);
            mp[key] = newNode;
            addNode(newNode);
        }
    }
};