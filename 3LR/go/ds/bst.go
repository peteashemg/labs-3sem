package ds

// BinaryTree — двоичное дерево поиска int (дубликаты не допускаются).
type BinaryTree struct {
	root *bstNode
	size int
}

type bstNode struct {
	value       int
	left, right *bstNode
}

func NewBinaryTree(values ...int) *BinaryTree {
	t := &BinaryTree{}
	for _, v := range values {
		t.Insert(v)
	}
	return t
}

// Insert возвращает false, если значение уже есть.
func (t *BinaryTree) Insert(v int) bool {
	p := &t.root
	for *p != nil {
		switch {
		case v < (*p).value:
			p = &(*p).left
		case v > (*p).value:
			p = &(*p).right
		default:
			return false
		}
	}
	*p = &bstNode{value: v}
	t.size++
	return true
}

func (t *BinaryTree) Contains(v int) bool {
	for n := t.root; n != nil; {
		switch {
		case v < n.value:
			n = n.left
		case v > n.value:
			n = n.right
		default:
			return true
		}
	}
	return false
}

func (t *BinaryTree) Erase(v int) bool {
	var removed bool
	t.root, removed = bstRemove(t.root, v)
	if removed {
		t.size--
	}
	return removed
}

func bstRemove(n *bstNode, v int) (*bstNode, bool) {
	if n == nil {
		return nil, false
	}
	var removed bool
	switch {
	case v < n.value:
		n.left, removed = bstRemove(n.left, v)
	case v > n.value:
		n.right, removed = bstRemove(n.right, v)
	default:
		if n.left == nil {
			return n.right, true
		}
		if n.right == nil {
			return n.left, true
		}
		m := n.right
		for m.left != nil {
			m = m.left
		}
		n.value = m.value
		n.right, _ = bstRemove(n.right, m.value)
		return n, true
	}
	return n, removed
}

func (t *BinaryTree) Len() int    { return t.size }
func (t *BinaryTree) Height() int { return bstHeight(t.root) }
func (t *BinaryTree) Clear()      { t.root, t.size = nil, 0 }

func bstHeight(n *bstNode) int {
	if n == nil {
		return 0
	}
	return 1 + max(bstHeight(n.left), bstHeight(n.right))
}

func (t *BinaryTree) Inorder() []int {
	out := make([]int, 0, t.size)
	var walk func(*bstNode)
	walk = func(n *bstNode) {
		if n != nil {
			walk(n.left)
			out = append(out, n.value)
			walk(n.right)
		}
	}
	walk(t.root)
	return out
}

func (t *BinaryTree) Preorder() []int {
	out := make([]int, 0, t.size)
	var walk func(*bstNode)
	walk = func(n *bstNode) {
		if n != nil {
			out = append(out, n.value)
			walk(n.left)
			walk(n.right)
		}
	}
	walk(t.root)
	return out
}

func (t *BinaryTree) Postorder() []int {
	out := make([]int, 0, t.size)
	var walk func(*bstNode)
	walk = func(n *bstNode) {
		if n != nil {
			walk(n.left)
			walk(n.right)
			out = append(out, n.value)
		}
	}
	walk(t.root)
	return out
}

// Values — прямой обход: по нему дерево восстанавливается точно той же формы.
func (t *BinaryTree) Values() []int { return t.Preorder() }

func (t *BinaryTree) Load(values []int) error {
	t.Clear()
	for _, v := range values {
		t.Insert(v)
	}
	return nil
}
