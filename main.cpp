#include <bits/stdc++.h>
using namespace std;

// 1. STATIC ARRAY
int a[100], n=0;
void staticArray(){
    int c,p,x;
    cout<<"\n1.Insert 2.Delete 3.Update 4.Search 5.Display\n"; cout<<"Enter your choice: "; cin>>c;
    if(c==1){cout<<"Enter insertion position and value: "; cin>>p>>x;if(p<0||p>n||n==100)cout<<"Invalid\n";else{for(int i=n;i>p;i--)a[i]=a[i-1];a[p]=x;n++;}}
    if(c==2){cout<<"Enter index to delete: "; cin>>p;if(p<0||p>=n)cout<<"Invalid\n";else{for(int i=p;i<n-1;i++)a[i]=a[i+1];n--;}}
    if(c==3){cout<<"Enter position and value: "; cin>>p>>x;if(p>=0&&p<n)a[p]=x;else cout<<"Invalid\n";}
    if(c==4){cout<<"Enter value to search: "; cin>>x;for(p=0;p<n&&a[p]!=x;p++);if(p==n)cout<<"Not found\n";else cout<<"Found at "<<p<<"\n";}
    if(c==5){}
    cout<<"Array: ";for(int i=0;i<n;i++)cout<<a[i]<<" ";cout<<"\n";
}

// 2. DYNAMIC ARRAY
struct Dynamic{
    int *v,size,cap;
    Dynamic(){size=0;cap=2;v=new int[cap];}
    void grow(){int *b=new int[cap*2];for(int i=0;i<size;i++)b[i]=v[i];delete[]v;v=b;cap*=2;}
    void push(int x){if(size==cap)grow();v[size++]=x;}
    void pop(){if(size==0)cout<<"Empty\n";else size--;}
    void show(){cout<<"Size "<<size<<" Capacity "<<cap<<": ";for(int i=0;i<size;i++)cout<<v[i]<<" ";cout<<"\n";}
} d;
void dynamicArray(){
    int c,x,p;cout<<"1.Push 2.Pop 3.Insert 4.Delete 5.Update 6.Search 7.Display\n";cout<<"Enter your choice: "; cin>>c;
    if(c==1){cout<<"Enter value: "; cin>>x;d.push(x);}
    if(c==2)d.pop();
    if(c==3){cout<<"Enter position and value: "; cin>>p>>x;if(p<0||p>d.size)cout<<"Invalid\n";else{if(d.size==d.cap)d.grow();for(int i=d.size;i>p;i--)d.v[i]=d.v[i-1];d.v[p]=x;d.size++;}}
    if(c==4){cout<<"Enter position to delete: "; cin>>p;if(p<0||p>=d.size)cout<<"Invalid\n";else{for(int i=p;i<d.size-1;i++)d.v[i]=d.v[i+1];d.size--;}}
    if(c==5){cout<<"Enter position and value: "; cin>>p>>x;if(p>=0&&p<d.size)d.v[p]=x;else cout<<"Invalid\n";}
    if(c==6){cout<<"Enter value to search: "; cin>>x;for(p=0;p<d.size&&d.v[p]!=x;p++);cout<<(p<d.size?"Found\n":"Not found\n");}
    d.show();
}

// 3. STACK AND CIRCULAR QUEUE
int s[100],top=-1,q[100],front=0,rear=-1,countQ=0;
void stackQueue(){
    int c,x;cout<<"1.Push 2.Pop 3.Show Stack 4.Enqueue 5.Dequeue 6.Show Queue\n";cout<<"Enter your choice: "; cin>>c;
    if(c==1){cout<<"Enter value: "; cin>>x;if(top<99)s[++top]=x;else cout<<"Stack full\n";}
    if(c==2){if(top<0)cout<<"Stack empty\n";else cout<<"Popped "<<s[top--]<<"\n";}
    if(c==3){cout<<"TOP: "<<top<<" Stack: ";for(int i=0;i<=top;i++)cout<<s[i]<<" ";}
    if(c==4){cout<<"Enter value: "; cin>>x;if(countQ==100)cout<<"Queue full\n";else{rear=(rear+1)%100;q[rear]=x;countQ++;}}
    if(c==5){if(countQ==0)cout<<"Queue empty\n";else{cout<<"Removed "<<q[front]<<"\n";front=(front+1)%100;countQ--;}}
    if(c==6){cout<<"FRONT "<<(countQ?front:-1)<<" REAR "<<(countQ?rear:-1)<<": ";for(int i=0;i<countQ;i++)cout<<q[(front+i)%100]<<" ";}
    cout<<"\n";
}

// 4. SINGLY LINKED LIST
struct Node{int data;Node*next;Node(int x){data=x;next=NULL;}};
Node*head=NULL;
void listShow(){Node*p=head;while(p){cout<<p->data<<" -> ";p=p->next;}cout<<"NULL\n";}
void linkedList(){
    int c,x,pos;cout<<"1.Insert beginning 2.Insert end 3.Insert position 4.Delete position 5.Search 6.Display\n";cout<<"Enter your choice: "; cin>>c;
    if(c>=1&&c<=3){
        cout<<"Enter value: "; cout<<"Enter value to insert: "; cin>>x;Node*t=new Node(x);
        if(c==1||head==NULL){t->next=head;head=t;}
        else{Node*p=head;int k=(c==2?999999:0);if(c==3)cout<<"Enter number of elements: "; cin>>k;
            if(c==2){while(p->next)p=p->next;p->next=t;}
            else if(k==0){t->next=head;head=t;}
            else{for(int i=0;i<k-1&&p->next;i++)p=p->next;t->next=p->next;p->next=t;}}
    }else if(c==4){
        cout<<"Enter position to delete: ";cin>>pos;if(!head)cout<<"Empty\n";else if(pos==0){Node*t=head;head=head->next;delete t;}
        else{Node*p=head;for(int i=0;i<pos-1&&p->next;i++)p=p->next;if(p->next){Node*t=p->next;p->next=t->next;delete t;}else cout<<"Invalid\n";}
    }else if(c==5){cout<<"Enter value: "; cin>>x;Node*p=head;int i=0;while(p&&p->data!=x){p=p->next;i++;}if(p)cout<<"Found at "<<i<<"\n";else cout<<"Not found\n";}
    listShow();
}

// 5. SET USING BST
struct Tree{int x;Tree*l,*r;Tree(int v){x=v;l=r=NULL;}};
Tree*root=NULL;
Tree*insertTree(Tree*t,int x){if(!t)return new Tree(x);if(x<t->x)t->l=insertTree(t->l,x);if(x>t->x)t->r=insertTree(t->r,x);return t;}
bool findTree(Tree*t,int x){if(!t)return false;if(t->x==x)return true;return x<t->x?findTree(t->l,x):findTree(t->r,x);}
void inorder(Tree*t){if(t){inorder(t->l);cout<<t->x<<" ";inorder(t->r);}}
Tree*minNode(Tree*t){while(t&&t->l)t=t->l;return t;}
Tree*deleteTree(Tree*t,int x){
    if(!t)return NULL;
    if(x<t->x)t->l=deleteTree(t->l,x);else if(x>t->x)t->r=deleteTree(t->r,x);
    else if(!t->l){Tree*r=t->r;delete t;return r;}else if(!t->r){Tree*l=t->l;delete t;return l;}
    else{Tree*m=minNode(t->r);t->x=m->x;t->r=deleteTree(t->r,m->x);}return t;
}
void bstMenu(){int c,x;cout<<"1.Insert 2.Delete 3.Search 4.Min 5.Max 6.Display\n";cout<<"Enter your choice: "; cin>>c;
    if(c==1){cout<<"Enter value: "; cin>>x;root=insertTree(root,x);}if(c==2){cout<<"Enter value: "; cin>>x;root=deleteTree(root,x);}
    if(c==3){cout<<"Enter value: "; cin>>x;cout<<(findTree(root,x)?"Found\n":"Not found\n");}
    if(c==4){Tree*t=minNode(root);if(t)cout<<t->x<<"\n";else cout<<"Empty\n";}
    if(c==5){Tree*t=root;while(t&&t->r)t=t->r;if(t)cout<<t->x<<"\n";else cout<<"Empty\n";}
    if(c==6){inorder(root);cout<<"\n";}
}

// 6. MIN / MAX HEAP
struct Heap{
    int h[100],n=0;bool minimum;
    Heap(bool m){minimum=m;}
    bool better(int x,int y){return minimum?x<y:x>y;}
    void add(int x){if(n==100)return;int i=n++;h[i]=x;while(i>0&&better(h[i],h[(i-1)/2])){int t=h[i];h[i]=h[(i-1)/2];h[(i-1)/2]=t;i=(i-1)/2;}}
    void removeRoot(){if(n==0){cout<<"Empty\n";return;}h[0]=h[--n];int i=0;while(2*i+1<n){int k=2*i+1;if(k+1<n&&better(h[k+1],h[k]))k++;if(better(h[i],h[k]))break;int t=h[i];h[i]=h[k];h[k]=t;i=k;}}
    void build(int a[],int size){n=0;for(int i=0;i<size;i++)add(a[i]);}
    void show(){for(int i=0;i<n;i++)cout<<h[i]<<" ";cout<<"\n";}
} minH(true),maxH(false);
void heapMenu(){int c,x,k,a[100];cout<<"1.Min insert 2.Min delete 3.Min build 4.Min show 5.Max insert 6.Max delete 7.Max build 8.Max show\n";cout<<"Enter your choice: "; cin>>c;
    Heap*h=(c<=4?&minH:&maxH);
    if(c==1||c==5){cout<<"Enter value: "; cin>>x;h->add(x);}if(c==2||c==6)h->removeRoot();
    if(c==3||c==7){cout<<"Enter number of elements: "; cin>>k;if(k<0||k>100){cout<<"Invalid\n";return;}for(int i=0;i<k;i++){cout<<"Enter element "<<i+1<<": "; cin>>a[i];}h->build(a,k);}
    h->show();
}

// 7. TOKENIZER, 8. INFIX TO POSTFIX
int prec(char c){if(c=='^')return 3;if(c=='*'||c=='/')return 2;if(c=='+'||c=='-')return 1;return 0;}
void expressionMenu(){
    cin.ignore();string exp;cout<<"Enter expression: ";getline(cin,exp);
    cout<<"Tokens: ";for(int i=0;i<(int)exp.size();i++)if(!isspace(exp[i]))cout<<exp[i]<<" ";cout<<"\n";
    char ops[200];int topOp=-1;string post="";
    for(int i=0;i<(int)exp.size();i++){
        char c=exp[i];if(isspace(c))continue;
        if(isdigit(c)){post+=c;post+=" ";}
        else if(c=='(')ops[++topOp]=c;
        else if(c==')'){while(topOp>=0&&ops[topOp]!='('){post+=ops[topOp--];post+=" ";}if(topOp>=0)topOp--;}
        else if(c=='+'||c=='-'||c=='*'||c=='/'||c=='^'){
            while(topOp>=0&&ops[topOp]!='('&&prec(ops[topOp])>=prec(c)){post+=ops[topOp--];post+=" ";}
            ops[++topOp]=c;
        }else cout<<"Invalid character: "<<c<<"\n";
    }
    while(topOp>=0){post+=ops[topOp--];post+=" ";}
    cout<<"Postfix: "<<post<<"\n";
}

// 9. POSTFIX EVALUATION
void postfixMenu(){
    cin.ignore();string line,token;cout<<"Enter space-separated postfix: ";getline(cin,line);
    double st[200];int topS=-1;istringstream in(line);
    while(in>>token){
        if(token=="+"||token=="-"||token=="*"||token=="/"||token=="^"){
            if(topS<1){cout<<"Invalid expression\n";return;}
            double b=st[topS--],a=st[topS--],v=0;
            if(token=="+")v=a+b;if(token=="-")v=a-b;if(token=="*")v=a*b;
            if(token=="/"){if(b==0){cout<<"Division by zero\n";return;}v=a/b;}
            if(token=="^")v=pow(a,b);st[++topS]=v;
        }else st[++topS]=atof(token.c_str());
    }
    if(topS==0)cout<<"Result = "<<st[0]<<"\n";else cout<<"Invalid expression\n";
}

int main(){
    int choice;
    do{
        cout<<"1.Static Array\n2.Dynamic Array\n3.Stack and Queue\n4.Linked List\n";
        cout<<"5.BST Set\n6.Min and Max Heap\n7.Tokenizer + Infix to Postfix\n8.Postfix Evaluation\n0.Exit\nChoice: ";
        cout<<"Enter menu number: "; cin>>choice;
        switch(choice){
            case 1:staticArray();break;case 2:dynamicArray();break;case 3:stackQueue();break;
            case 4:linkedList();break;case 5:bstMenu();break;case 6:heapMenu();break;
            case 7:expressionMenu();break;case 8:postfixMenu();break;
        }
    }while(choice!=0);
    return 0;
}
