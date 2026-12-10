package main

func stackPush(c *Container, v string) {
	c.Head = &Node{Val: v, Next: c.Head}
	c.Size++
}

func stackExec(c *Container, op int, a []string) string {
	switch op {
	case OpSPush:
		if len(a) < 1 {
			return errArgs
		}
		stackPush(c, a[0])
		return a[0]
	case OpSPop:
		if c.Head == nil {
			return errEmpty
		}
		v := c.Head.Val
		c.Head = c.Head.Next
		c.Size--
		return v
	case OpSPeek:
		if c.Head == nil {
			return errEmpty
		}
		return c.Head.Val
	}
	return errUnsupported
}

func stackShow(c *Container) string {
	if c.Head == nil {
		return "(empty)"
	}
	s := "top: "
	for n := c.Head; n != nil; n = n.Next {
		s += n.Val + " "
	}
	return s
}

// в файле первой записана вершина, поэтому кладём с конца
func stackLoad(c *Container, t []string) {
	for i := len(t) - 1; i >= 0; i-- {
		stackPush(c, t[i])
	}
}
