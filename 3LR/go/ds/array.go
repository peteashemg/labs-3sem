package ds

// Array — динамический массив int.
type Array struct {
	data []int
}

func NewArray(values ...int) *Array {
	d := make([]int, len(values))
	copy(d, values)
	return &Array{data: d}
}

func (a *Array) Len() int { return len(a.data) }
func (a *Array) Cap() int { return cap(a.data) }

func (a *Array) Reserve(n int) {
	if n > cap(a.data) {
		nd := make([]int, len(a.data), n)
		copy(nd, a.data)
		a.data = nd
	}
}

func (a *Array) PushBack(v int) { a.data = append(a.data, v) }

func (a *Array) PopBack() (int, error) {
	if len(a.data) == 0 {
		return 0, ErrEmpty
	}
	v := a.data[len(a.data)-1]
	a.data = a.data[:len(a.data)-1]
	return v, nil
}

func (a *Array) At(i int) (int, error) {
	if i < 0 || i >= len(a.data) {
		return 0, ErrIndex
	}
	return a.data[i], nil
}

func (a *Array) Set(i, v int) error {
	if i < 0 || i >= len(a.data) {
		return ErrIndex
	}
	a.data[i] = v
	return nil
}

func (a *Array) Insert(i, v int) error {
	if i < 0 || i > len(a.data) {
		return ErrIndex
	}
	a.data = append(a.data, 0)
	copy(a.data[i+1:], a.data[i:])
	a.data[i] = v
	return nil
}

func (a *Array) Erase(i int) error {
	if i < 0 || i >= len(a.data) {
		return ErrIndex
	}
	copy(a.data[i:], a.data[i+1:])
	a.data = a.data[:len(a.data)-1]
	return nil
}

func (a *Array) Clear() { a.data = a.data[:0] }

func (a *Array) Values() []int {
	out := make([]int, len(a.data))
	copy(out, a.data)
	return out
}

func (a *Array) Load(values []int) error {
	a.data = append(a.data[:0], values...)
	return nil
}
