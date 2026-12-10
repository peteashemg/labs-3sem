package ds

import (
	"errors"
	"testing"
)

func TestArray(t *testing.T) {
	a := NewArray(1, 2, 3)
	a.PushBack(4)
	if v, err := a.PopBack(); err != nil || v != 4 {
		t.Fatalf("PopBack = %d, %v", v, err)
	}
	if err := a.Insert(0, 9); err != nil {
		t.Fatal(err)
	}
	if err := a.Insert(a.Len(), 7); err != nil {
		t.Fatal(err)
	}
	checkInts(t, a.Values(), []int{9, 1, 2, 3, 7})
	if err := a.Erase(1); err != nil {
		t.Fatal(err)
	}
	if err := a.Set(0, 5); err != nil {
		t.Fatal(err)
	}
	checkInts(t, a.Values(), []int{5, 2, 3, 7})
	if v, err := a.At(3); err != nil || v != 7 {
		t.Fatalf("At(3) = %d, %v", v, err)
	}
	for _, bad := range []int{-1, a.Len()} {
		if _, err := a.At(bad); !errors.Is(err, ErrIndex) {
			t.Errorf("At(%d): %v", bad, err)
		}
		if err := a.Set(bad, 0); !errors.Is(err, ErrIndex) {
			t.Errorf("Set(%d): %v", bad, err)
		}
		if err := a.Erase(bad); !errors.Is(err, ErrIndex) {
			t.Errorf("Erase(%d): %v", bad, err)
		}
	}
	if err := a.Insert(a.Len()+1, 0); !errors.Is(err, ErrIndex) {
		t.Errorf("Insert past end: %v", err)
	}
	if err := a.Insert(-1, 0); !errors.Is(err, ErrIndex) {
		t.Errorf("Insert(-1): %v", err)
	}
	a.Reserve(100)
	if a.Cap() < 100 {
		t.Errorf("Cap = %d", a.Cap())
	}
	a.Reserve(1)
	a.Clear()
	if a.Len() != 0 {
		t.Fatal("Clear failed")
	}
	if _, err := a.PopBack(); !errors.Is(err, ErrEmpty) {
		t.Errorf("PopBack on empty: %v", err)
	}
	if err := a.Load([]int{1, 2}); err != nil {
		t.Fatal(err)
	}
	checkInts(t, a.Values(), []int{1, 2})
}
