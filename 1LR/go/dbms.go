package main

// коды типов контейнеров
const (
	ARR = iota + 1
	FLIST
	LLIST
	STACK
	QUEUE
	TREE
)

// коды команд (списки F и L используют общие коды)
const (
	OpPrint = iota + 1
	OpMPush
	OpMDel
	OpMGet
	OpMSet
	OpMLen
	OpPush
	OpPushH
	OpPushB
	OpPushA
	OpDel
	OpDelH
	OpDelT
	OpDelB
	OpDelA
	OpFind
	OpGet
	OpGetI
	OpGetR
	OpSPush
	OpSPop
	OpSPeek
	OpQPush
	OpQPop
	OpQPeek
	OpTInsert
	OpTAdd
	OpTSearch
	OpTFull
	OpTGet
	OpTPre
	OpTIn
	OpTPost
)

const (
	errArgs        = "ERR: not enough arguments"
	errNF          = "ERR: not found"
	errEmpty       = "ERR: empty"
	errRange       = "ERR: index out of range"
	errUnsupported = "ERR: unsupported"
)

// узел списка, стека и очереди; Prev только у двусвязного
type Node struct {
	Val        string
	Next, Prev *Node
}

// узел Full Binary Tree
type TNode struct {
	Val         string
	Left, Right *TNode
}

type Container struct {
	Kind       int
	Arr        []string // массив
	Head, Tail *Node    // список, очередь: начало; стек: вершина
	Root       *TNode   // дерево
	Size       int
}

type Db map[string]*Container
