package main

import (
	"bufio"
	"os"
	"strings"
)

func nodeTokens(c *Container) []string {
	var o []string
	for n := c.Head; n != nil; n = n.Next {
		o = append(o, n.Val)
	}
	return o
}

// формат файла: буква типа, имя, значения через пробел
func saveDb(db Db, file string) {
	var sb strings.Builder
	for name, c := range db {
		var tokens []string
		switch c.Kind {
		case ARR:
			tokens = c.Arr
		case TREE:
			tokens = treeTokens(c)
		default:
			tokens = nodeTokens(c)
		}
		sb.WriteString(string("MFLSQT"[c.Kind-1]) + " " + name)
		for _, tok := range tokens {
			sb.WriteString(" " + tok)
		}
		sb.WriteString("\n")
	}
	os.WriteFile(file, []byte(sb.String()), 0644)
}

func loadDb(db Db, file string) bool {
	f, err := os.Open(file)
	if err != nil {
		return false
	}
	defer f.Close()
	sc := bufio.NewScanner(f)
	sc.Buffer(make([]byte, 1<<20), 1<<26)
	for sc.Scan() {
		w := strings.Fields(sc.Text())
		if len(w) < 2 {
			continue
		}
		kind := kindOf(w[0][0])
		if kind == 0 {
			continue
		}
		c := &Container{Kind: kind}
		db[w[1]] = c
		tokens := w[2:]
		switch kind {
		case ARR:
			c.Arr = append([]string{}, tokens...)
		case FLIST:
			flistLoad(c, tokens)
		case LLIST:
			llistLoad(c, tokens)
		case STACK:
			stackLoad(c, tokens)
		case QUEUE:
			queueLoad(c, tokens)
		case TREE:
			treeLoad(c, tokens)
		}
	}
	return true
}
