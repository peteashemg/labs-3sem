package ds

import (
	"errors"
	"testing"
)

func TestLinkedList(t *testing.T) {
	l := NewLinkedList(2, 3)
	l.PushFront(1)
	l.PushBack(4)
	checkInts(t, l.Values(), []int{1, 2, 3, 4})
	if err := l.Insert(0, 0); err != nil {
		t.Fatal(err)
	}
	if err := l.Insert(l.Len(), 5); err != nil {
		t.Fatal(err)
	}
	if err := l.Insert(2, 99); err != nil {
		t.Fatal(err)
	}
	checkInts(t, l.Values(), []int{0, 1, 99, 2, 3, 4, 5})
	if err := l.Erase(2); err != nil {
		t.Fatal(err)
	}
	if err := l.Erase(0); err != nil {
		t.Fatal(err)
	}
	if err := l.Erase(l.Len() - 1); err != nil {
		t.Fatal(err)
	}
	checkInts(t, l.Values(), []int{1, 2, 3, 4})
	if err := l.Erase(1); err != nil {
		t.Fatal(err)
	}
	checkInts(t, l.Values(), []int{1, 3, 4})
	if v, err := l.At(2); err != nil || v != 4 {
		t.Fatalf("At(2) = %d, %v", v, err)
	}
	for _, bad := range []int{-1, 3, 10} {
		if _, err := l.At(bad); !errors.Is(err, ErrIndex) {
			t.Errorf("At(%d): %v", bad, err)
		}
		if err := l.Erase(bad); !errors.Is(err, ErrIndex) {
			t.Errorf("Erase(%d): %v", bad, err)
		}
	}
	if err := l.Insert(9, 0); !errors.Is(err, ErrIndex) {
		t.Errorf("Insert(9): %v", err)
	}
	if err := l.Insert(-1, 0); !errors.Is(err, ErrIndex) {
		t.Errorf("Insert(-1): %v", err)
	}
	for _, want := range []int{1, 3, 4} {
		if v, err := l.PopFront(); err != nil || v != want {
			t.Fatalf("PopFront = %d, %v; want %d", v, err, want)
		}
	}
	if _, err := l.PopFront(); !errors.Is(err, ErrEmpty) {
		t.Errorf("PopFront on empty: %v", err)
	}
	l.PushBack(8)
	l.PushBack(9)
	if err := l.Erase(1); err != nil {
		t.Fatal(err)
	}
	l.PushBack(10)
	checkInts(t, l.Values(), []int{8, 10})
	l.Clear()
	if l.Len() != 0 {
		t.Fatal("Clear failed")
	}
	if err := l.Load([]int{5, 6}); err != nil {
		t.Fatal(err)
	}
	checkInts(t, l.Values(), []int{5, 6})
}

func TestDoublyLinkedList(t *testing.T) {
	d := NewDoublyLinkedList(1, 2, 3)
	d.PushFront(0)
	d.PushBack(4)
	checkInts(t, d.Values(), []int{0, 1, 2, 3, 4})
	checkInts(t, d.Reversed(), []int{4, 3, 2, 1, 0})
	if v, err := d.PopFront(); err != nil || v != 0 {
		t.Fatalf("PopFront = %d, %v", v, err)
	}
	if v, err := d.PopBack(); err != nil || v != 4 {
		t.Fatalf("PopBack = %d, %v", v, err)
	}
	checkInts(t, d.Values(), []int{1, 2, 3})
	for i := 0; i < 3; i++ {
		if _, err := d.PopBack(); err != nil {
			t.Fatal(err)
		}
	}
	if _, err := d.PopFront(); !errors.Is(err, ErrEmpty) {
		t.Errorf("PopFront on empty: %v", err)
	}
	if _, err := d.PopBack(); !errors.Is(err, ErrEmpty) {
		t.Errorf("PopBack on empty: %v", err)
	}
	if err := d.Load([]int{7, 8}); err != nil {
		t.Fatal(err)
	}
	if d.Len() != 2 {
		t.Fatalf("Len = %d", d.Len())
	}
	d.Clear()
	if d.Len() != 0 {
		t.Fatal("Clear failed")
	}
}
