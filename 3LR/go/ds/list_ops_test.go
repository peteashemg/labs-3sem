package ds

import (
	"errors"
	"reflect"
	"testing"
)

func TestLinkedListPopBackFrontBack(t *testing.T) {
	l := NewLinkedList(1, 2, 3)
	if v, err := l.Back(); err != nil || v != 3 {
		t.Fatalf("Back = %d, %v", v, err)
	}
	if v, err := l.PopBack(); err != nil || v != 3 {
		t.Fatalf("PopBack = %d, %v", v, err)
	}
	if v, err := l.Front(); err != nil || v != 1 {
		t.Fatalf("Front = %d, %v", v, err)
	}
	l.PopBack()
	l.PopBack()
	if !l.Empty() {
		t.Fatal("list must be empty")
	}
	if _, err := l.PopBack(); !errors.Is(err, ErrEmpty) {
		t.Fatalf("PopBack on empty: %v", err)
	}
	if _, err := l.Front(); !errors.Is(err, ErrEmpty) {
		t.Fatalf("Front on empty: %v", err)
	}
	if _, err := l.Back(); !errors.Is(err, ErrEmpty) {
		t.Fatalf("Back on empty: %v", err)
	}
}

func TestDoublyLinkedListOps(t *testing.T) {
	l := NewDoublyLinkedList(1, 3)
	if err := l.Insert(1, 2); err != nil {
		t.Fatal(err)
	}
	_ = l.Insert(0, 0)
	_ = l.Insert(4, 4)
	if want := []int{0, 1, 2, 3, 4}; !reflect.DeepEqual(l.Values(), want) {
		t.Fatalf("Values = %v, want %v", l.Values(), want)
	}
	if err := l.Insert(9, 1); !errors.Is(err, ErrIndex) {
		t.Fatalf("Insert out of range: %v", err)
	}
	if v, err := l.At(3); err != nil || v != 3 {
		t.Fatalf("At(3) = %d, %v", v, err)
	}
	if v, err := l.At(0); err != nil || v != 0 {
		t.Fatalf("At(0) = %d, %v", v, err)
	}
	if _, err := l.At(5); !errors.Is(err, ErrIndex) {
		t.Fatalf("At out of range: %v", err)
	}
	_ = l.Erase(0)
	_ = l.Erase(2)
	_ = l.Erase(2)
	if want := []int{2, 1}; !reflect.DeepEqual(l.Reversed(), want) {
		t.Fatalf("Reversed = %v, want %v", l.Reversed(), want)
	}
	if err := l.Erase(2); !errors.Is(err, ErrIndex) {
		t.Fatalf("Erase out of range: %v", err)
	}
	if v, err := l.Front(); err != nil || v != 1 {
		t.Fatalf("Front = %d, %v", v, err)
	}
	if v, err := l.Back(); err != nil || v != 2 {
		t.Fatalf("Back = %d, %v", v, err)
	}
	if l.Empty() {
		t.Fatal("list must not be empty")
	}
}
