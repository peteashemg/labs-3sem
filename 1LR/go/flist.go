package main

import (
	"strconv"
	"strings"
)

func flistFind(c *Container, v string) *Node {
	for n := c.Head; n != nil; n = n.Next {
		if n.Val == v {
			return n
		}
	}
	return nil
}

// предшественник ищется обходом с головы
func flistPred(c *Container, n *Node) *Node {
	var p *Node
	for x := c.Head; x != nil && x != n; x = x.Next {
		p = x
	}
	return p
}

// вставка после p, p == nil значит в голову
func flistInsert(c *Container, p *Node, v string) {
	n := &Node{Val: v}
	if p != nil {
		n.Next = p.Next
		p.Next = n
	} else {
		n.Next = c.Head
		c.Head = n
	}
	if n.Next == nil {
		c.Tail = n
	}
	c.Size++
}

func flistErase(c *Container, n *Node) {
	p := flistPred(c, n)
	if p != nil {
		p.Next = n.Next
	} else {
		c.Head = n.Next
	}
	if n.Next == nil {
		c.Tail = p
	}
	c.Size--
}

func flistExec(c *Container, op int, a []string) string {
	switch op {
	case OpPush:
		if len(a) < 1 {
			return errArgs
		}
		flistInsert(c, c.Tail, a[0])
		return a[0]
	case OpPushH:
		if len(a) < 1 {
			return errArgs
		}
		flistInsert(c, nil, a[0])
		return a[0]
	case OpPushB:
		if len(a) < 2 {
			return errArgs
		}
		n := flistFind(c, a[0])
		if n == nil {
			return errNF
		}
		flistInsert(c, flistPred(c, n), a[1])
		return a[1]
	case OpPushA:
		if len(a) < 2 {
			return errArgs
		}
		n := flistFind(c, a[0])
		if n == nil {
			return errNF
		}
		flistInsert(c, n, a[1])
		return a[1]
	case OpDel:
		if len(a) < 1 {
			return errArgs
		}
		n := flistFind(c, a[0])
		if n == nil {
			return errNF
		}
		flistErase(c, n)
		return "OK"
	case OpDelH:
		if c.Head == nil {
			return errEmpty
		}
		flistErase(c, c.Head)
		return "OK"
	case OpDelT:
		if c.Tail == nil {
			return errEmpty
		}
		flistErase(c, c.Tail)
		return "OK"
	case OpDelB:
		if len(a) < 1 {
			return errArgs
		}
		n := flistFind(c, a[0])
		if n == nil {
			return errNF
		}
		p := flistPred(c, n)
		if p == nil {
			return "ERR: no element before"
		}
		flistErase(c, p)
		return "OK"
	case OpDelA:
		if len(a) < 1 {
			return errArgs
		}
		n := flistFind(c, a[0])
		if n == nil {
			return errNF
		}
		if n.Next == nil {
			return "ERR: no element after"
		}
		flistErase(c, n.Next)
		return "OK"
	case OpFind:
		if len(a) < 1 {
			return errArgs
		}
		i := 0
		for n := c.Head; n != nil; n = n.Next {
			if n.Val == a[0] {
				return "TRUE (index " + strconv.Itoa(i) + ")"
			}
			i++
		}
		return "FALSE"
	case OpGet:
		return flistShow(c)
	case OpGetI:
		if len(a) < 1 {
			return errArgs
		}
		i, ok := idx(a[0], c.Size)
		if !ok {
			return errRange
		}
		n := c.Head
		for ; i > 0; i-- {
			n = n.Next
		}
		return n.Val
	}
	return errUnsupported
}

func flistShow(c *Container) string {
	var parts []string
	for n := c.Head; n != nil; n = n.Next {
		parts = append(parts, n.Val)
	}
	if len(parts) == 0 {
		return "(empty)"
	}
	return strings.Join(parts, " -> ")
}

func flistLoad(c *Container, t []string) {
	for _, v := range t {
		flistInsert(c, c.Tail, v)
	}
}
