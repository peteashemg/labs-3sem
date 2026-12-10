package main

import (
	"bytes"
	"fmt"
	"log"

	"lab3go/ds"
)

func main() {
	tree := ds.NewBinaryTree(5, 3, 8, 1, 4)
	table := ds.NewHashTable()
	table.Insert(1, 100)
	table.Insert(2, 200)

	var buf bytes.Buffer
	if err := ds.SaveText(&buf, tree); err != nil {
		log.Fatal(err)
	}
	fmt.Printf("tree text:\n%s", buf.String())

	restored := ds.NewBinaryTree()
	if err := ds.LoadText(&buf, restored); err != nil {
		log.Fatal(err)
	}
	fmt.Println("tree inorder:", restored.Inorder())

	buf.Reset()
	if err := ds.SaveBinary(&buf, table); err != nil {
		log.Fatal(err)
	}
	fmt.Printf("hash binary: %d bytes\n", buf.Len())

	rt := ds.NewHashTable()
	if err := ds.LoadBinary(&buf, rt); err != nil {
		log.Fatal(err)
	}
	v, ok := rt.Find(2)
	fmt.Println("hash[2] =", v, ok)
}
