package main

import "strings"

// вставка в первое свободное место при обходе в ширину
func treeInsert(c *Container, v string) {
	n := &TNode{Val: v}
	c.Size++
	if c.Root == nil {
		c.Root = n
		return
	}
	q := []*TNode{c.Root}
	for len(q) > 0 {
		x := q[0]
		q = q[1:]
		if x.Left == nil {
			x.Left = n
			return
		}
		if x.Right == nil {
			x.Right = n
			return
		}
		q = append(q, x.Left, x.Right)
	}
}

func treeFind(r *TNode, v string) *TNode {
	if r == nil {
		return nil
	}
	if r.Val == v {
		return r
	}
	if x := treeFind(r.Left, v); x != nil {
		return x
	}
	return treeFind(r.Right, v)
}

// full: у каждого узла либо ноль, либо два потомка
func isFull(n *TNode) bool {
	if n == nil || (n.Left == nil && n.Right == nil) {
		return true
	}
	return n.Left != nil && n.Right != nil && isFull(n.Left) && isFull(n.Right)
}

func levelOrder(root *TNode) []string {
	var out []string
	if root == nil {
		return out
	}
	q := []*TNode{root}
	for len(q) > 0 {
		x := q[0]
		q = q[1:]
		out = append(out, x.Val)
		if x.Left != nil {
			q = append(q, x.Left)
		}
		if x.Right != nil {
			q = append(q, x.Right)
		}
	}
	return out
}

// mode: 0 прямой, 1 симметричный, 2 обратный обход
func walk(n *TNode, mode int, o *[]string) {
	if n == nil {
		return
	}
	if mode == 0 {
		*o = append(*o, n.Val)
	}
	walk(n.Left, mode, o)
	if mode == 1 {
		*o = append(*o, n.Val)
	}
	walk(n.Right, mode, o)
	if mode == 2 {
		*o = append(*o, n.Val)
	}
}

func join(v []string) string {
	if len(v) == 0 {
		return "(empty)"
	}
	return strings.Join(v, " ")
}

func boolStr(b bool) string {
	if b {
		return "TRUE"
	}
	return "FALSE"
}

func treeExec(c *Container, op int, a []string) string {
	var o []string
	switch op {
	case OpTInsert:
		if len(a) < 1 {
			return errArgs
		}
		if a[0] == "#" {
			return "ERR: '#' is reserved"
		}
		treeInsert(c, a[0])
		return a[0]
	case OpTAdd: // родитель, L или R, значение
		if len(a) < 3 {
			return errArgs
		}
		if a[2] == "#" || (a[1] != "L" && a[1] != "R") {
			return "ERR: bad arguments"
		}
		p := treeFind(c.Root, a[0])
		if p == nil {
			return errNF
		}
		slot := &p.Right
		if a[1] == "L" {
			slot = &p.Left
		}
		if *slot != nil {
			return "ERR: slot occupied"
		}
		*slot = &TNode{Val: a[2]}
		c.Size++
		return a[2]
	case OpTSearch:
		if len(a) < 1 {
			return errArgs
		}
		return boolStr(treeFind(c.Root, a[0]) != nil)
	case OpTFull:
		return boolStr(isFull(c.Root))
	case OpTGet:
		return join(levelOrder(c.Root))
	case OpTPre:
		walk(c.Root, 0, &o)
		return join(o)
	case OpTIn:
		walk(c.Root, 1, &o)
		return join(o)
	case OpTPost:
		walk(c.Root, 2, &o)
		return join(o)
	}
	return errUnsupported
}

// дерево повёрнуто набок: правое поддерево сверху
func printNode(n *TNode, depth int, sb *strings.Builder) {
	if n == nil {
		return
	}
	printNode(n.Right, depth+1, sb)
	sb.WriteString(strings.Repeat(" ", depth*4) + n.Val + "\n")
	printNode(n.Left, depth+1, sb)
}

func treeShow(c *Container) string {
	var sb strings.Builder
	printNode(c.Root, 0, &sb)
	if sb.Len() == 0 {
		return "(empty)"
	}
	return strings.TrimRight(sb.String(), "\n")
}

// в файле дерево хранится прямым обходом, "#" означает пустое место
func ser(n *TNode, o *[]string) {
	if n == nil {
		*o = append(*o, "#")
		return
	}
	*o = append(*o, n.Val)
	ser(n.Left, o)
	ser(n.Right, o)
}

func deser(t []string, i *int, count *int) *TNode {
	if *i >= len(t) || t[*i] == "#" {
		*i++
		return nil
	}
	n := &TNode{Val: t[*i]}
	*i++
	*count++
	n.Left = deser(t, i, count)
	n.Right = deser(t, i, count)
	return n
}

func treeTokens(c *Container) []string {
	var o []string
	ser(c.Root, &o)
	return o
}

func treeLoad(c *Container, t []string) {
	i := 0
	c.Root = deser(t, &i, &c.Size)
}
