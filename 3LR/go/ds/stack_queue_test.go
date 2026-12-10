package ds

import (
	"errors"
	"testing"
)

func TestStack(t *testing.T) {
	s := NewStack(1, 2)
	s.Push(3)
	if v, err := s.Peek(); err != nil || v != 3 {
		t.Fatalf("Peek = %d, %v", v, err)
	}
	for _, want := range []int{3, 2, 1} {
		if v, err := s.Pop(); err != nil || v != want {
			t.Fatalf("Pop = %d, %v; want %d", v, err, want)
		}
	}
	if _, err := s.Pop(); !errors.Is(err, ErrEmpty) {
		t.Errorf("Pop on empty: %v", err)
	}
	if _, err := s.Peek(); !errors.Is(err, ErrEmpty) {
		t.Errorf("Peek on empty: %v", err)
	}
	if err := s.Load([]int{4, 5}); err != nil {
		t.Fatal(err)
	}
	checkInts(t, s.Values(), []int{4, 5})
}

func TestQueue(t *testing.T) {
	q := NewQueue(1, 2)
	q.Enqueue(3)
	if v, err := q.Front(); err != nil || v != 1 {
		t.Fatalf("Front = %d, %v", v, err)
	}
	for i := 0; i < 100; i++ {
		q.Enqueue(i)
	}
	for i := 1; i <= 3; i++ {
		if v, err := q.Dequeue(); err != nil || v != i {
			t.Fatalf("Dequeue = %d, %v; want %d", v, err, i)
		}
	}
	if q.Len() != 100 {
		t.Fatalf("Len = %d", q.Len())
	}
	checkInts(t, q.Values()[:2], []int{0, 1})
	for q.Len() > 0 {
		if _, err := q.Dequeue(); err != nil {
			t.Fatal(err)
		}
	}
	if _, err := q.Dequeue(); !errors.Is(err, ErrEmpty) {
		t.Errorf("Dequeue on empty: %v", err)
	}
	if _, err := q.Front(); !errors.Is(err, ErrEmpty) {
		t.Errorf("Front on empty: %v", err)
	}
	if err := q.Load([]int{9}); err != nil {
		t.Fatal(err)
	}
	checkInts(t, q.Values(), []int{9})
}
