package ds

// Queue — очередь int (FIFO) на срезе с указателем головы.
type Queue struct {
	items []int
	head  int
}

func NewQueue(values ...int) *Queue {
	q := &Queue{}
	q.items = append(q.items, values...)
	return q
}

func (q *Queue) Len() int { return len(q.items) - q.head }

func (q *Queue) Enqueue(v int) { q.items = append(q.items, v) }

func (q *Queue) Front() (int, error) {
	if q.Len() == 0 {
		return 0, ErrEmpty
	}
	return q.items[q.head], nil
}

func (q *Queue) Dequeue() (int, error) {
	if q.Len() == 0 {
		return 0, ErrEmpty
	}
	v := q.items[q.head]
	q.head++
	if q.head > 0 && q.head*2 >= len(q.items) {
		q.items = append([]int(nil), q.items[q.head:]...)
		q.head = 0
	}
	return v, nil
}

func (q *Queue) Values() []int {
	out := make([]int, q.Len())
	copy(out, q.items[q.head:])
	return out
}

func (q *Queue) Load(values []int) error {
	q.items = append([]int(nil), values...)
	q.head = 0
	return nil
}
