package ds

import "testing"

func TestBinaryTree(t *testing.T) {
	bt := NewBinaryTree(5, 3, 8, 1, 4, 7, 9)
	if bt.Insert(5) {
		t.Error("duplicate inserted")
	}
	if bt.Len() != 7 || bt.Height() != 3 {
		t.Fatalf("Len=%d Height=%d", bt.Len(), bt.Height())
	}
	checkInts(t, bt.Inorder(), []int{1, 3, 4, 5, 7, 8, 9})
	checkInts(t, bt.Preorder(), []int{5, 3, 1, 4, 8, 7, 9})
	checkInts(t, bt.Postorder(), []int{1, 4, 3, 7, 9, 8, 5})
	if !bt.Contains(4) || bt.Contains(6) {
		t.Error("Contains wrong")
	}
	if !bt.Erase(1) {
		t.Error("leaf erase failed")
	}
	if !bt.Erase(5) { // два потомка: замена на преемника 7
		t.Error("two-children erase failed")
	}
	if !bt.Erase(3) { // один потомок
		t.Error("one-child erase failed")
	}
	if !bt.Erase(8) { // два потомка
		t.Error("two-children erase failed")
	}
	if bt.Erase(100) {
		t.Error("erased missing value")
	}
	checkInts(t, bt.Inorder(), []int{4, 7, 9})
	if bt.Len() != 3 {
		t.Errorf("Len = %d", bt.Len())
	}
	bt.Clear()
	if bt.Len() != 0 || bt.Height() != 0 || len(bt.Inorder()) != 0 {
		t.Error("Clear failed")
	}
	if err := bt.Load([]int{2, 1, 3}); err != nil {
		t.Fatal(err)
	}
	checkInts(t, bt.Values(), []int{2, 1, 3})
}
