class LRUCache {
public:

    class Node{
            public :
            int key,val;
            Node* next;
            Node* prev;
            Node(int k,int v){
                key=k;
                val=v;
                prev=next=NULL;
            }

    };
    Node* head= new Node(-1,-1);
    Node* tail= new Node(-1,-1);
   
    unordered_map<int,Node*>m;
    int limit;

    LRUCache(int capacity) {
        limit=capacity;
        head->next=tail;
        tail->prev =head;
    }
    
    int get(int key) {
        if(m.find(key)==m.end()){
            return -1;
        }
        Node* ansnode=m[key];
        int ans=m[key]->val;
        //m.erase[key];
        delNode(ansnode);
        addNode(ansnode);
        //m[key]=ansnode;
        return ans;
    }
    void addNode(Node * newNode){
        Node* oldnext=head->next;
        head->next=newNode;
        oldnext->prev=newNode;
        newNode->next=oldnext;
        newNode->prev=head;
    }
    void delNode(Node * oldNode){
        Node* oldnext=oldNode->next;
        Node* oldprev=oldNode->prev;
        oldprev->next=oldnext;
        oldnext->prev=oldprev;
    }
    void put(int key, int value) {
        if(m.find(key)!=m.end()){
            Node * oldNode=m[key];
            delNode(oldNode);
            m.erase(key);
        }
        if(m.size()==limit){
            m.erase(tail->prev->key);
            delNode(tail->prev);
        }
        Node * newNode =new Node(key,value);
        addNode(newNode);
        m[key]=newNode;
    }
};

/**
 * Your LRUCache object will be instantiated and called as such:
 * LRUCache* obj = new LRUCache(capacity);
 * int param_1 = obj->get(key);
 * obj->put(key,value);
 */