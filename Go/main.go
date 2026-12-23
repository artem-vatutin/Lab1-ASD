package main

import (
	"flag"
	"fmt"
)

func main() {
	filePath := flag.String("file", "", "path to storage file")
	queryStr := flag.String("query", "", "query command")
	flag.Parse()

	if *filePath == "" || *queryStr == "" {
		fmt.Println("Usage: ./dbms --file <filename> --query '<COMMAND> <NAME> [ARGS...]'")
		return
	}

	db := NewStorageEngine()
	db.LoadFromFile(*filePath)
	db.ExecuteQuery(*queryStr, *filePath)
}
