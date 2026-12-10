package ds

// Stack — стек int на срезе (LIFO).
type Stack struct {
	items []int
}

func NewStack(values ...int) *Stack {
	s := &Stack{}
	s.items = append(s.items, values...)
	return s
}

func (s *Stack) Push(v int) { s.items = append(s.items, v) }
func (s *Stack) Len() int   { return len(s.items) }

func (s *Stack) Pop() (int, error) {
	if len(s.items) == 0 {
		return 0, ErrEmpty
	}
	v := s.items[len(s.items)-1]
	s.items = s.items[:len(s.items)-1]
	return v, nil
}

func (s *Stack) Peek() (int, error) {
	if len(s.items) == 0 {
		return 0, ErrEmpty
	}
	return s.items[len(s.items)-1], nil
}

func (s *Stack) Values() []int {
	out := make([]int, len(s.items))
	copy(out, s.items)
	return out
}

func (s *Stack) Load(values []int) error {
	s.items = append(s.items[:0], values...)
	return nil
}
