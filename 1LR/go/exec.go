package main

import (
	"strconv"
	"strings"
)

var table = buildTable()

func buildTable() map[string]int {
	t := map[string]int{
		"MPUSH": OpMPush, "MDEL": OpMDel, "MGET": OpMGet, "MSET": OpMSet, "MLEN": OpMLen,
		"LGETR": OpGetR,
		"SPUSH": OpSPush, "SPOP": OpSPop, "SPEEK": OpSPeek,
		"QPUSH": OpQPush, "QPOP": OpQPop, "QPEEK": OpQPeek,
		"TINSERT": OpTInsert, "TADD": OpTAdd, "TSEARCH": OpTSearch, "ISMEMBER": OpTSearch,
		"TFULL": OpTFull, "TGET": OpTGet,
		"TPREORDER": OpTPre, "TINORDER": OpTIn, "TPOSTORDER": OpTPost,
		"PRINT": OpPrint,
	}
	// команды списков одинаковы для односвязного (F) и двусвязного (L)
	lst := map[string]int{
		"PUSH": OpPush, "PUSHH": OpPushH, "PUSHB": OpPushB, "PUSHA": OpPushA,
		"DEL": OpDel, "DELH": OpDelH, "DELT": OpDelT, "DELB": OpDelB, "DELA": OpDelA,
		"FIND": OpFind, "GET": OpGet, "GETI": OpGetI,
	}
	for suffix, op := range lst {
		for _, pre := range []string{"F", "L"} {
			t[pre+suffix] = op
		}
	}
	return t
}

func kindOf(l byte) int {
	switch l {
	case 'M':
		return ARR
	case 'F':
		return FLIST
	case 'L':
		return LLIST
	case 'S':
		return STACK
	case 'Q':
		return QUEUE
	case 'T':
		return TREE
	}
	return 0
}

// команды, которые создают контейнер при первом обращении
func creates(op int) bool {
	switch op {
	case OpMPush, OpPush, OpPushH, OpSPush, OpQPush, OpTInsert:
		return true
	}
	return false
}

func idx(s string, lim int) (int, bool) {
	i, err := strconv.Atoi(s)
	return i, err == nil && i >= 0 && i < lim
}

func show(c *Container) string {
	switch c.Kind {
	case ARR:
		return arrayShow(c)
	case FLIST:
		return flistShow(c)
	case LLIST:
		return llistShow(c)
	case STACK:
		return stackShow(c)
	case QUEUE:
		return queueShow(c)
	case TREE:
		return treeShow(c)
	}
	return ""
}

func execute(db Db, q string) string {
	t := strings.Fields(q)
	if len(t) < 2 {
		return "ERR: usage: COMMAND name [args]"
	}
	op, ok := table[t[0]]
	if !ok {
		return "ERR: unknown command " + t[0]
	}
	name, a := t[1], t[2:]

	c, exists := db[name]
	if !exists {
		if !creates(op) {
			return "ERR: no such container: " + name
		}
		c = &Container{Kind: kindOf(t[0][0])}
		db[name] = c
	}

	// PRINT и ISMEMBER работают с контейнером любого типа
	generic := op == OpPrint || t[0] == "ISMEMBER"
	if !generic && c.Kind != kindOf(t[0][0]) {
		return "ERR: wrong container type"
	}
	if t[0] == "ISMEMBER" && c.Kind != TREE {
		return "ERR: not a tree"
	}
	if op == OpPrint {
		return show(c)
	}

	switch c.Kind {
	case ARR:
		return arrayExec(c, op, a)
	case FLIST:
		return flistExec(c, op, a)
	case LLIST:
		return llistExec(c, op, a)
	case STACK:
		return stackExec(c, op, a)
	case QUEUE:
		return queueExec(c, op, a)
	case TREE:
		return treeExec(c, op, a)
	}
	return errUnsupported
}
