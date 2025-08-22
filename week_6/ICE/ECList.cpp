#include "ECListNode.h"
#include "ECList.h"

// Linked list 
ECList :: ECList() 
{

}
  
// insert node with value val after a node
// if node is NULL, insert to the front
void ECList :: Insert(int val, ECListNode *pPre)
{
    ECListNode *myNode = new ECListNode(val);

    

    if(pPre == nullptr){
        myNode->SetNext(pHead);
        pHead = myNode;
    }else{
        myNode->SetNext(pPre->GetNext());
        pPre->SetNext(myNode);
    }
    numNodes++;

}

// delete a node
void ECList :: Delete(ECListNode *pNode)
{
    if(pNode == pHead){
        pHead = pHead->GetNext();
    }else{
        ECListNode *prev = pHead;
        while(prev->GetNext() != pNode){
            prev=prev->GetNext();
        }
        prev->SetNext(pNode->GetNext());
    }
    delete pNode;
    numNodes--;
}

// get a node with value; if multiple nodes with the same value, return the first from head
ECListNode * ECList::GetNode(int val)
{
    ECListNode *current = pHead;

    while(current != nullptr){
        if(current->GetValue() == val){
            return current;
        }
        current = current->GetNext();
    }
    return nullptr;
}

// get the number of nodes in the list
int ECList:: GetSize() const
{
}

