package ds

// LinkedList — односвязный список int.
type LinkedList struct {
	head, tail *lnode
	size       int
}

type lnode struct {
	value int
	next  *lnode
}

func NewLinkedList(values ...int) *LinkedList {
	l := &LinkedList{}
	for _, v := range values {
		l.PushBack(v)
	}
	return l
}

func (l *LinkedList) Len() int { return l.size }

func (l *LinkedList) PushFront(v int) {
	l.head = &lnode{value: v, next: l.head}
	if l.tail == nil {
		l.tail = l.head
	}
	l.size++
}

func (l *LinkedList) PushBack(v int) {
	n := &lnode{value: v}
	if l.tail == nil {
		l.head = n
	} else {
		l.tail.next = n
	}
	l.tail = n
	l.size++
}

func (l *LinkedList) PopFront() (int, error) {
	if l.head == nil {
		return 0, ErrEmpty
	}
	v := l.head.value
	l.head = l.head.next
	if l.head == nil {
		l.tail = nil
	}
	l.size--
	return v, nil
}

// nodeAt возвращает узел с индексом i (0 <= i < size).
func (l *LinkedList) nodeAt(i int) (*lnode, error) {
	if i < 0 || i >= l.size {
		return nil, ErrIndex
	}
	p := l.head
	for ; i > 0; i-- {
		p = p.next
	}
	return p, nil
}

func (l *LinkedList) At(i int) (int, error) {
	n, err := l.nodeAt(i)
	if err != nil {
		return 0, err
	}
	return n.value, nil
}

func (l *LinkedList) Insert(i, v int) error {
	if i < 0 || i > l.size {
		return ErrIndex
	}
	if i == l.size {
		l.PushBack(v)
		return nil
	}
	if i == 0 {
		l.PushFront(v)
		return nil
	}
	prev, _ := l.nodeAt(i - 1)
	prev.next = &lnode{value: v, next: prev.next}
	l.size++
	return nil
}

func (l *LinkedList) Erase(i int) error {
	if i < 0 || i >= l.size {
		return ErrIndex
	}
	if i == 0 {
		l.head = l.head.next
		if l.head == nil {
			l.tail = nil
		}
	} else {
		prev, _ := l.nodeAt(i - 1)
		prev.next = prev.next.next
		if prev.next == nil {
			l.tail = prev
		}
	}
	l.size--
	return nil
}

func (l *LinkedList) Clear() { l.head, l.tail, l.size = nil, nil, 0 }

func (l *LinkedList) Values() []int {
	out := make([]int, 0, l.size)
	for p := l.head; p != nil; p = p.next {
		out = append(out, p.value)
	}
	return out
}

func (l *LinkedList) Load(values []int) error {
	l.Clear()
	for _, v := range values {
		l.PushBack(v)
	}
	return nil
}

// DoublyLinkedList — двусвязный список int.
type DoublyLinkedList struct {
	head, tail *dnode
	size       int
}

type dnode struct {
	value      int
	prev, next *dnode
}

func NewDoublyLinkedList(values ...int) *DoublyLinkedList {
	l := &DoublyLinkedList{}
	for _, v := range values {
		l.PushBack(v)
	}
	return l
}

func (l *DoublyLinkedList) Len() int { return l.size }

func (l *DoublyLinkedList) PushFront(v int) {
	n := &dnode{value: v, next: l.head}
	if l.head != nil {
		l.head.prev = n
	} else {
		l.tail = n
	}
	l.head = n
	l.size++
}

func (l *DoublyLinkedList) PushBack(v int) {
	n := &dnode{value: v, prev: l.tail}
	if l.tail != nil {
		l.tail.next = n
	} else {
		l.head = n
	}
	l.tail = n
	l.size++
}

func (l *DoublyLinkedList) PopFront() (int, error) {
	if l.head == nil {
		return 0, ErrEmpty
	}
	n := l.head
	l.head = n.next
	if l.head != nil {
		l.head.prev = nil
	} else {
		l.tail = nil
	}
	l.size--
	return n.value, nil
}

func (l *DoublyLinkedList) PopBack() (int, error) {
	if l.tail == nil {
		return 0, ErrEmpty
	}
	n := l.tail
	l.tail = n.prev
	if l.tail != nil {
		l.tail.next = nil
	} else {
		l.head = nil
	}
	l.size--
	return n.value, nil
}

func (l *DoublyLinkedList) Clear() { l.head, l.tail, l.size = nil, nil, 0 }

// Values возвращает элементы от головы к хвосту.
func (l *DoublyLinkedList) Values() []int {
	out := make([]int, 0, l.size)
	for p := l.head; p != nil; p = p.next {
		out = append(out, p.value)
	}
	return out
}

// Reversed возвращает элементы от хвоста к голове.
func (l *DoublyLinkedList) Reversed() []int {
	out := make([]int, 0, l.size)
	for p := l.tail; p != nil; p = p.prev {
		out = append(out, p.value)
	}
	return out
}

func (l *DoublyLinkedList) Load(values []int) error {
	l.Clear()
	for _, v := range values {
		l.PushBack(v)
	}
	return nil
}

// ---- Дополнительные операции: приводят набор операций LinkedList к набору C++ ----

// Empty сообщает, пуст ли список.
func (l *LinkedList) Empty() bool { return l.size == 0 }

// Front возвращает первый элемент.
func (l *LinkedList) Front() (int, error) {
	if l.head == nil {
		return 0, ErrEmpty
	}
	return l.head.value, nil
}

// Back возвращает последний элемент.
func (l *LinkedList) Back() (int, error) {
	if l.tail == nil {
		return 0, ErrEmpty
	}
	return l.tail.value, nil
}

// PopBack удаляет последний элемент. Для односвязного списка это O(n):
// нужно найти предпоследний узел.
func (l *LinkedList) PopBack() (int, error) {
	if l.head == nil {
		return 0, ErrEmpty
	}
	v := l.tail.value
	if l.head == l.tail {
		l.head, l.tail = nil, nil
	} else {
		prev, _ := l.nodeAt(l.size - 2)
		prev.next = nil
		l.tail = prev
	}
	l.size--
	return v, nil
}

// Empty сообщает, пуст ли список.
func (l *DoublyLinkedList) Empty() bool { return l.size == 0 }

// Front возвращает первый элемент.
func (l *DoublyLinkedList) Front() (int, error) {
	if l.head == nil {
		return 0, ErrEmpty
	}
	return l.head.value, nil
}

// Back возвращает последний элемент.
func (l *DoublyLinkedList) Back() (int, error) {
	if l.tail == nil {
		return 0, ErrEmpty
	}
	return l.tail.value, nil
}

// nodeAt возвращает узел с индексом i; обход идёт с ближайшего конца.
func (l *DoublyLinkedList) nodeAt(i int) (*dnode, error) {
	if i < 0 || i >= l.size {
		return nil, ErrIndex
	}
	if i < l.size/2 {
		p := l.head
		for ; i > 0; i-- {
			p = p.next
		}
		return p, nil
	}
	p := l.tail
	for j := l.size - 1; j > i; j-- {
		p = p.prev
	}
	return p, nil
}

// At возвращает элемент с индексом i.
func (l *DoublyLinkedList) At(i int) (int, error) {
	n, err := l.nodeAt(i)
	if err != nil {
		return 0, err
	}
	return n.value, nil
}

// Insert вставляет значение v перед позицией i (0 <= i <= size).
func (l *DoublyLinkedList) Insert(i, v int) error {
	if i < 0 || i > l.size {
		return ErrIndex
	}
	if i == l.size {
		l.PushBack(v)
		return nil
	}
	if i == 0 {
		l.PushFront(v)
		return nil
	}
	next, _ := l.nodeAt(i)
	prev := next.prev
	n := &dnode{value: v, prev: prev, next: next}
	prev.next = n
	next.prev = n
	l.size++
	return nil
}

// Erase удаляет элемент с индексом i.
func (l *DoublyLinkedList) Erase(i int) error {
	n, err := l.nodeAt(i)
	if err != nil {
		return err
	}
	if n.prev != nil {
		n.prev.next = n.next
	} else {
		l.head = n.next
	}
	if n.next != nil {
		n.next.prev = n.prev
	} else {
		l.tail = n.prev
	}
	l.size--
	return nil
}
