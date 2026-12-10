package ds

import "errors"

const (
	initialBuckets = 8
	loadNum        = 3 // коэффициент загрузки 3/4
	loadDen        = 4
)

type hentry struct {
	key, value int
	next       *hentry
}

// HashTable — хеш-таблица int→int с цепочками (separate chaining).
type HashTable struct {
	buckets []*hentry
	size    int
}

func NewHashTable() *HashTable {
	return &HashTable{buckets: make([]*hentry, initialBuckets)}
}

func (t *HashTable) index(key int) int {
	hv := uint64(key) * 0x9E3779B97F4A7C15
	return int((hv >> 32) % uint64(len(t.buckets)))
}

func (t *HashTable) Len() int { return t.size }

func (t *HashTable) Insert(key, value int) {
	i := t.index(key)
	for e := t.buckets[i]; e != nil; e = e.next {
		if e.key == key {
			e.value = value
			return
		}
	}
	t.buckets[i] = &hentry{key: key, value: value, next: t.buckets[i]}
	t.size++
	if t.size*loadDen > len(t.buckets)*loadNum {
		t.rehash(len(t.buckets) * 2)
	}
}

func (t *HashTable) Find(key int) (int, bool) {
	for e := t.buckets[t.index(key)]; e != nil; e = e.next {
		if e.key == key {
			return e.value, true
		}
	}
	return 0, false
}

func (t *HashTable) Erase(key int) bool {
	pp := &t.buckets[t.index(key)]
	for *pp != nil {
		if (*pp).key == key {
			*pp = (*pp).next
			t.size--
			return true
		}
		pp = &(*pp).next
	}
	return false
}

func (t *HashTable) rehash(n int) {
	old := t.buckets
	t.buckets = make([]*hentry, n)
	for _, head := range old {
		for e := head; e != nil; {
			next := e.next
			i := t.index(e.key)
			e.next = t.buckets[i]
			t.buckets[i] = e
			e = next
		}
	}
}

func (t *HashTable) Clear() {
	t.buckets = make([]*hentry, initialBuckets)
	t.size = 0
}

// Values возвращает пары key, value подряд.
func (t *HashTable) Values() []int {
	out := make([]int, 0, 2*t.size)
	for _, head := range t.buckets {
		for e := head; e != nil; e = e.next {
			out = append(out, e.key, e.value)
		}
	}
	return out
}

func (t *HashTable) Load(values []int) error {
	if len(values)%2 != 0 {
		return errors.Join(ErrFormat, errors.New("odd number of values"))
	}
	t.Clear()
	for i := 0; i < len(values); i += 2 {
		t.Insert(values[i], values[i+1])
	}
	return nil
}
