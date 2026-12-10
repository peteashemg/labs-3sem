package main

import (
	"bufio"
	"fmt"
	"os"
)

// один запрос:  go run . --file file.data --query 'SPUSH mystack item'
// интерактивно: go run . [--file file.data], выход по exit
func main() {
	file, query := "file.data", ""
	for i := 1; i+1 < len(os.Args); i += 2 {
		switch os.Args[i] {
		case "--file":
			file = os.Args[i+1]
		case "--query":
			query = os.Args[i+1]
		}
	}

	db := Db{}
	if !loadDb(db, file) {
		fmt.Fprintf(os.Stderr, "файл %s не найден, будет создан новый\n", file)
	}

	if query != "" {
		fmt.Println(execute(db, query))
		saveDb(db, file)
		return
	}

	fmt.Printf("файл данных: %s, введите команду (exit - выход)\n", file)
	sc := bufio.NewScanner(os.Stdin)
	fmt.Print("> ")
	for sc.Scan() {
		line := sc.Text()
		if line == "exit" || line == "quit" {
			break
		}
		if line != "" {
			fmt.Println(execute(db, line))
			saveDb(db, file)
		}
		fmt.Print("> ")
	}
}
