package main

import (
	"strconv"
	"strings"
)

func llistFind(c *Container, v string) *Node {
	for n := c.Head; n != nil; n = n.Next {
		if n.Val == v {
			return n
		}
	}
	return nil
}

// вставка после p, p == nil значит в голову
func llistInsert(c *Container, p *Node, v string) {
	n := &Node{Val: v, Prev: p}
	if p != nil {
		n.Next = p.Next
	} else {
		n.Next = c.Head
	}
	if n.Next != nil {
		n.Next.Prev = n
	} else {
		c.Tail = n
	}
	if p != nil {
		p.Next = n
	} else {
		c.Head = n
	}
	c.Size++
}

func llistErase(c *Container, n *Node) {
	if n.Prev != nil {
		n.Prev.Next = n.Next
	} else {
		c.Head = n.Next
	}
	if n.Next != nil {
		n.Next.Prev = n.Prev
	} else {
		c.Tail = n.Prev
	}
	c.Size--
}

func llistExec(c *Container, op int, a []string) string {
	switch op {
	case OpPush:
		if len(a) < 1 {
			return errArgs
		}
		llistInsert(c, c.Tail, a[0])
		return a[0]
	case OpPushH:
		if len(a) < 1 {
			return errArgs
		}
		llistInsert(c, nil, a[0])
		return a[0]
	case OpPushB:
		if len(a) < 2 {
			return errArgs
		}
		n := llistFind(c, a[0])
		if n == nil {
			return errNF
		}
		llistInsert(c, n.Prev, a[1])
		return a[1]
	case OpPushA:
		if len(a) < 2 {
			return errArgs
		}
		n := llistFind(c, a[0])
		if n == nil {
			return errNF
		}
		llistInsert(c, n, a[1])
		return a[1]
	case OpDel:
		if len(a) < 1 {
			return errArgs
		}
		n := llistFind(c, a[0])
		if n == nil {
			return errNF
		}
		llistErase(c, n)
		return "OK"
	case OpDelH:
		if c.Head == nil {
			return errEmpty
		}
		llistErase(c, c.Head)
		return "OK"
	case OpDelT:
		if c.Tail == nil {
			return errEmpty
		}
		llistErase(c, c.Tail)
		return "OK"
	case OpDelB:
		if len(a) < 1 {
			return errArgs
		}
		n := llistFind(c, a[0])
		if n == nil {
			return errNF
		}
		if n.Prev == nil {
			return "ERR: no element before"
		}
		llistErase(c, n.Prev)
		return "OK"
	case OpDelA:
		if len(a) < 1 {
			return errArgs
		}
		n := llistFind(c, a[0])
		if n == nil {
			return errNF
		}
		if n.Next == nil {
			return "ERR: no element after"
		}
		llistErase(c, n.Next)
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
		return llistShow(c)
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
	case OpGetR:
		var parts []string
		for n := c.Tail; n != nil; n = n.Prev {
			parts = append(parts, n.Val)
		}
		if len(parts) == 0 {
			return "(empty)"
		}
		return strings.Join(parts, " <-> ")
	}
	return errUnsupported
}

func llistShow(c *Container) string {
	var parts []string
	for n := c.Head; n != nil; n = n.Next {
		parts = append(parts, n.Val)
	}
	if len(parts) == 0 {
		return "(empty)"
	}
	return strings.Join(parts, " <-> ")
}

func llistLoad(c *Container, t []string) {
	for _, v := range t {
		llistInsert(c, c.Tail, v)
	}
}
