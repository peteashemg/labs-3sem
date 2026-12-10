package ds

import (
	"errors"
	"testing"
)

func TestHashTable(t *testing.T) {
	h := NewHashTable()
	const n = 1000
	for i := 0; i < n; i++ {
		h.Insert(i*7, i)
	}
	if h.Len() != n {
		t.Fatalf("Len = %d", h.Len())
	}
	for i := 0; i < n; i++ {
		if v, ok := h.Find(i * 7); !ok || v != i {
			t.Fatalf("Find(%d) = %d, %v", i*7, v, ok)
		}
	}
	if _, ok := h.Find(-1); ok {
		t.Error("Find(-1) found")
	}
	h.Insert(7, 555)
	if h.Len() != n {
		t.Error("update changed Len")
	}
	if v, _ := h.Find(7); v != 555 {
		t.Errorf("updated value = %d", v)
	}
	if !h.Erase(0) || h.Erase(0) {
		t.Error("Erase semantics wrong")
	}
	if h.Len() != n-1 {
		t.Errorf("Len after erase = %d", h.Len())
	}
	for i := 1; i < n; i++ {
		if !h.Erase(i * 7) {
			t.Fatalf("Erase(%d) failed", i*7)
		}
	}
	if h.Len() != 0 {
		t.Fatalf("Len = %d, want 0", h.Len())
	}
	h.Insert(1, 2)
	h.Clear()
	if h.Len() != 0 {
		t.Fatal("Clear failed")
	}
	if err := h.Load([]int{1, 2, 3}); !errors.Is(err, ErrFormat) {
		t.Errorf("odd Load err = %v", err)
	}
	if err := h.Load([]int{1, 2, 3, 4}); err != nil {
		t.Fatal(err)
	}
	if v, ok := h.Find(3); !ok || v != 4 {
		t.Errorf("Find(3) = %d, %v", v, ok)
	}
}
