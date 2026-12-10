package main

func queuePush(c *Container, v string) {
	n := &Node{Val: v}
	if c.Tail != nil {
		c.Tail.Next = n
	} else {
		c.Head = n
	}
	c.Tail = n
	c.Size++
}

func queueExec(c *Container, op int, a []string) string {
	switch op {
	case OpQPush:
		if len(a) < 1 {
			return errArgs
		}
		queuePush(c, a[0])
		return a[0]
	case OpQPop:
		if c.Head == nil {
			return errEmpty
		}
		v := c.Head.Val
		c.Head = c.Head.Next
		if c.Head == nil {
			c.Tail = nil
		}
		c.Size--
		return v
	case OpQPeek:
		if c.Head == nil {
			return errEmpty
		}
		return c.Head.Val
	}
	return errUnsupported
}

func queueShow(c *Container) string {
	if c.Head == nil {
		return "(empty)"
	}
	s := "front: "
	for n := c.Head; n != nil; n = n.Next {
		s += n.Val + " "
	}
	return s
}

func queueLoad(c *Container, t []string) {
	for _, v := range t {
		queuePush(c, v)
	}
}
