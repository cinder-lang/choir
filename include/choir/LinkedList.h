#ifndef CHOIR__LINKED_LIST_H_
#define CHOIR__LINKED_LIST_H_


#define choirLL_Append(HeadPtr, TailPtr, Elem)          (*(HeadPtr) ? (*(TailPtr))->next = (Elem) : *(HeadPtr) = *(TailPtr) = (Elem))
#define choirLL_Insert(HeadPtr, TailPtr, After, Elem)   ((After) ? ((Elem)->next = (After)->next, (After)->next = (Elem)) : ((Elem)->next = *(HeadPtr), (*(HeadPtr) = (Elem)), *(TailPtr) ? (void) 0 : (*(TailPtr) = (Elem))))

#define choir2LL_Append(HeadPtr, TailPtr, Elem)         (*(HeadPtr) ? ((*(TailPtr))->next = (Elem), (Elem)->prev = *(TailPtr)) : *(HeadPtr) = *(TailPtr) = (Elem))
#define choir2LL_Insert(HeadPtr, TailPtr, After, Elem)  ((After) ? ((Elem)->prev = (After), (Elem)->next = (After)->next, ((After)->next ? (After)->next->prev = (Elem) : (void) 0), (After)->next = (Elem)) : ((Elem)->next = *(HeadPtr), (*(HeadPtr) = (Elem)), (*(TailPtr) ? (void) 0 : (*(TailPtr) = (Elem)))))


#endif /* CHOIR__LINKED_LIST_H_ */
