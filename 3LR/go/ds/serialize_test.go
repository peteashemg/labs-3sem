package ds

import (
	"bytes"
	"encoding/binary"
	"errors"
	"testing"
)

type failWriter struct{}

func (failWriter) Write([]byte) (int, error) { return 0, errors.New("boom") }

func TestSerializeRoundTrip(t *testing.T) {
	cases := []struct {
		name string
		src  Serializable
		dst  Serializable
	}{
		{"array", NewArray(1, -2, 3), NewArray()},
		{"empty array", NewArray(), NewArray(7)},
		{"list", NewLinkedList(4, 5), NewLinkedList()},
		{"dlist", NewDoublyLinkedList(6), NewDoublyLinkedList()},
		{"stack", NewStack(1, 2), NewStack()},
		{"queue", NewQueue(3, 4), NewQueue()},
		{"tree", NewBinaryTree(5, 2, 8), NewBinaryTree()},
		{"hash", hashOf(1, 10, 2, 20), NewHashTable()},
	}
	for _, c := range cases {
		var tb, bb bytes.Buffer
		if err := SaveText(&tb, c.src); err != nil {
			t.Fatalf("%s SaveText: %v", c.name, err)
		}
		if err := LoadText(&tb, c.dst); err != nil {
			t.Fatalf("%s LoadText: %v", c.name, err)
		}
		checkInts(t, c.dst.Values(), c.src.Values())
		if err := SaveBinary(&bb, c.src); err != nil {
			t.Fatalf("%s SaveBinary: %v", c.name, err)
		}
		if err := LoadBinary(&bb, c.dst); err != nil {
			t.Fatalf("%s LoadBinary: %v", c.name, err)
		}
		checkInts(t, c.dst.Values(), c.src.Values())
	}
}

func hashOf(kv ...int) *HashTable {
	h := NewHashTable()
	_ = h.Load(kv)
	return h
}

func TestSerializeErrors(t *testing.T) {
	a := NewArray(1)
	if err := LoadText(bytes.NewBufferString("abc"), a); err == nil {
		t.Error("bad count accepted")
	}
	if err := LoadText(bytes.NewBufferString("-1\n"), a); !errors.Is(err, ErrFormat) {
		t.Errorf("negative count: %v", err)
	}
	if err := LoadText(bytes.NewBufferString("2\n1 x\n"), a); err == nil {
		t.Error("bad value accepted")
	}
	if err := LoadText(bytes.NewBufferString("3\n1 2 3\n"), NewHashTable()); !errors.Is(err, ErrFormat) {
		t.Errorf("odd hash text: %v", err)
	}
	if err := LoadBinary(bytes.NewReader(nil), a); err == nil {
		t.Error("empty binary accepted")
	}
	var neg bytes.Buffer
	_ = binary.Write(&neg, binary.LittleEndian, int64(-5))
	if err := LoadBinary(&neg, a); !errors.Is(err, ErrFormat) {
		t.Errorf("negative binary count: %v", err)
	}
	var trunc bytes.Buffer
	_ = binary.Write(&trunc, binary.LittleEndian, int64(3))
	if err := LoadBinary(&trunc, a); err == nil {
		t.Error("truncated binary accepted")
	}
	if err := SaveText(failWriter{}, a); err == nil {
		t.Error("SaveText ignored write error")
	}
	if err := SaveBinary(failWriter{}, a); err == nil {
		t.Error("SaveBinary ignored write error")
	}
	if err := LoadBinary(bytes.NewReader(nil), a); err == nil {
		t.Error("nil reader accepted")
	}
}
