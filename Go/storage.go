package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
)

type StorageEngine struct {
	arrays map[string]*DynVector
	flists map[string]*ForwardChain
	llists map[string]*BidirectionalChain
	stacks map[string]*LifoStack
	queues map[string]*FifoQueue
	trees  map[string]*CompleteBinTree
}

func NewStorageEngine() *StorageEngine {
	return &StorageEngine{
		arrays: make(map[string]*DynVector),
		flists: make(map[string]*ForwardChain),
		llists: make(map[string]*BidirectionalChain),
		stacks: make(map[string]*LifoStack),
		queues: make(map[string]*FifoQueue),
		trees:  make(map[string]*CompleteBinTree),
	}
}

func (db *StorageEngine) LoadFromFile(path string) {
	f, err := os.Open(path)
	if err != nil {
		return
	}
	defer f.Close()

	sc := bufio.NewScanner(f)
	for sc.Scan() {
		parts := strings.Fields(sc.Text())
		if len(parts) < 2 {
			continue
		}
		tag, name, vals := parts[0], parts[1], parts[2:]
		switch tag {
		case "M":
			db.arrays[name] = &DynVector{}
			for _, v := range vals {
				db.arrays[name].Append(v)
			}
		case "F":
			db.flists[name] = &ForwardChain{}
			for _, v := range vals {
				db.flists[name].AddTail(v)
			}
		case "L":
			db.llists[name] = &BidirectionalChain{}
			for _, v := range vals {
				db.llists[name].AddTail(v)
			}
		case "S":
			db.stacks[name] = &LifoStack{}
			for i := len(vals) - 1; i >= 0; i-- {
				db.stacks[name].PushItem(vals[i])
			}
		case "Q":
			db.queues[name] = &FifoQueue{}
			for _, v := range vals {
				db.queues[name].Enqueue(v)
			}
		case "T":
			db.trees[name] = &CompleteBinTree{}
			for _, v := range vals {
				k, err := strconv.Atoi(v)
				if err == nil {
					db.trees[name].InsertKey(k)
				}
			}
		}
	}
}

func (db *StorageEngine) SaveToFile(path string) {
	f, err := os.Create(path)
	if err != nil {
		return
	}
	defer f.Close()

	for k, v := range db.arrays {
		fmt.Fprintf(f, "M %s %s\n", k, v.Dump())
	}
	for k, v := range db.flists {
		fmt.Fprintf(f, "F %s %s\n", k, v.Dump())
	}
	for k, v := range db.llists {
		fmt.Fprintf(f, "L %s %s\n", k, v.Dump())
	}
	for k, v := range db.stacks {
		fmt.Fprintf(f, "S %s %s\n", k, v.Dump())
	}
	for k, v := range db.queues {
		fmt.Fprintf(f, "Q %s %s\n", k, v.Dump())
	}
	for k, v := range db.trees {
		fmt.Fprintf(f, "T %s %s\n", k, v.DumpLevelOrder())
	}
}

func (db *StorageEngine) ExecuteQuery(queryStr, filePath string) {
	tokens := strings.Fields(queryStr)
	if len(tokens) < 2 {
		return
	}
	cmd, name := tokens[0], tokens[1]
	modified := false

	switch cmd {
	case "MPUSH":
		if _, ok := db.arrays[name]; !ok {
			db.arrays[name] = &DynVector{}
		}
		db.arrays[name].Append(tokens[2])
		fmt.Println(tokens[2])
		modified = true
	case "MPUSHIDX":
		idx, _ := strconv.Atoi(tokens[2])
		if _, ok := db.arrays[name]; !ok {
			db.arrays[name] = &DynVector{}
		}
		if db.arrays[name].InsertAt(idx, tokens[3]) {
			fmt.Println(tokens[3])
			modified = true
		}
	case "MGET":
		idx, _ := strconv.Atoi(tokens[2])
		if arr, ok := db.arrays[name]; ok {
			fmt.Println(arr.GetAt(idx))
		}
	case "MSET":
		idx, _ := strconv.Atoi(tokens[2])
		if arr, ok := db.arrays[name]; ok && arr.ReplaceAt(idx, tokens[3]) {
			fmt.Println(tokens[3])
			modified = true
		}
	case "MDEL":
		idx, _ := strconv.Atoi(tokens[2])
		if arr, ok := db.arrays[name]; ok && arr.RemoveAt(idx) {
			fmt.Println("OK")
			modified = true
		}
	case "MLEN":
		if arr, ok := db.arrays[name]; ok {
			fmt.Println(arr.Length())
		}
	case "FPUSH":
		if _, ok := db.flists[name]; !ok {
			db.flists[name] = &ForwardChain{}
		}
		db.flists[name].AddHead(tokens[2])
		fmt.Println(tokens[2])
		modified = true
	case "FPUSHB":
		if _, ok := db.flists[name]; !ok {
			db.flists[name] = &ForwardChain{}
		}
		db.flists[name].AddTail(tokens[2])
		fmt.Println(tokens[2])
		modified = true
	case "FPUSHAFTER":
		if fl, ok := db.flists[name]; ok && fl.AddAfter(tokens[2], tokens[3]) {
			fmt.Println(tokens[3])
			modified = true
		}
	case "FPUSHBEFORE":
		if fl, ok := db.flists[name]; ok && fl.AddBefore(tokens[2], tokens[3]) {
			fmt.Println(tokens[3])
			modified = true
		}
	case "FDEL":
		if fl, ok := db.flists[name]; ok && fl.DropHead() {
			fmt.Println("OK")
			modified = true
		}
	case "FDELB", "FDELBACK":
		if fl, ok := db.flists[name]; ok && fl.DropTail() {
			fmt.Println("OK")
			modified = true
		}
	case "FDELAFTER":
		if fl, ok := db.flists[name]; ok && fl.DropAfter(tokens[2]) {
			fmt.Println("OK")
			modified = true
		}
	case "FDELBEFORE":
		if fl, ok := db.flists[name]; ok && fl.DropBefore(tokens[2]) {
			fmt.Println("OK")
			modified = true
		}
	case "FDELVAL":
		if fl, ok := db.flists[name]; ok && fl.DropByValue(tokens[2]) {
			fmt.Println("OK")
			modified = true
		}
	case "FFIND":
		if fl, ok := db.flists[name]; ok {
			fmt.Printf("Позиция: %d\nOK\n", fl.IndexOf(tokens[2]))
		}
	case "LPUSH":
		if _, ok := db.llists[name]; !ok {
			db.llists[name] = &BidirectionalChain{}
		}
		db.llists[name].AddHead(tokens[2])
		fmt.Println(tokens[2])
		modified = true
	case "LPUSHB":
		if _, ok := db.llists[name]; !ok {
			db.llists[name] = &BidirectionalChain{}
		}
		db.llists[name].AddTail(tokens[2])
		fmt.Println(tokens[2])
		modified = true
	case "LPUSHAFTER":
		if ll, ok := db.llists[name]; ok && ll.AddAfter(tokens[2], tokens[3]) {
			fmt.Println(tokens[3])
			modified = true
		}
	case "LPUSHBEFORE":
		if ll, ok := db.llists[name]; ok && ll.AddBefore(tokens[2], tokens[3]) {
			fmt.Println(tokens[3])
			modified = true
		}
	case "LDEL":
		if ll, ok := db.llists[name]; ok && ll.DropHead() {
			fmt.Println("OK")
			modified = true
		}
	case "LDELB", "LDELBACK":
		if ll, ok := db.llists[name]; ok && ll.DropTail() {
			fmt.Println("OK")
			modified = true
		}
	case "LDELAFTER":
		if ll, ok := db.llists[name]; ok && ll.DropAfter(tokens[2]) {
			fmt.Println("OK")
			modified = true
		}
	case "LDELBEFORE":
		if ll, ok := db.llists[name]; ok && ll.DropBefore(tokens[2]) {
			fmt.Println("OK")
			modified = true
		}
	case "LDELVAL":
		if ll, ok := db.llists[name]; ok && ll.DropByValue(tokens[2]) {
			fmt.Println("OK")
			modified = true
		}
	case "LFIND":
		if ll, ok := db.llists[name]; ok {
			fmt.Printf("Позиция: %d\nOK\n", ll.IndexOf(tokens[2]))
		}
	case "SPUSH":
		if _, ok := db.stacks[name]; !ok {
			db.stacks[name] = &LifoStack{}
		}
		db.stacks[name].PushItem(tokens[2])
		fmt.Println(tokens[2])
		modified = true
	case "SPOP":
		if st, ok := db.stacks[name]; ok {
			fmt.Println(st.PopItem())
			modified = true
		}
	case "STOP":
		if st, ok := db.stacks[name]; ok {
			fmt.Println(st.PeekItem())
		}
	case "QPUSH":
		if _, ok := db.queues[name]; !ok {
			db.queues[name] = &FifoQueue{}
		}
		db.queues[name].Enqueue(tokens[2])
		fmt.Println(tokens[2])
		modified = true
	case "QPOP":
		if q, ok := db.queues[name]; ok {
			fmt.Println(q.Dequeue())
			modified = true
		}
	case "QGET":
		if q, ok := db.queues[name]; ok {
			fmt.Println(q.FrontItem())
		}
	case "TINSERT":
		k, _ := strconv.Atoi(tokens[2])
		if _, ok := db.trees[name]; !ok {
			db.trees[name] = &CompleteBinTree{}
		}
		db.trees[name].InsertKey(k)
		fmt.Println(k)
		modified = true
	case "ISMEMBER", "TFIND":
		k, _ := strconv.Atoi(tokens[2])
		if tr, ok := db.trees[name]; ok {
			if tr.SearchKey(k) {
				fmt.Println("TRUE")
			} else {
				fmt.Println("FALSE")
			}
		}
	case "TISCOMPLETE":
		if tr, ok := db.trees[name]; ok {
			if tr.VerifyComplete() {
				fmt.Println("TRUE")
			} else {
				fmt.Println("FALSE")
			}
		}
	case "TISFULL":
		if tr, ok := db.trees[name]; ok {
			if tr.VerifyFull() {
				fmt.Println("TRUE")
			} else {
				fmt.Println("FALSE")
			}
		}
	case "TPRINTTREE":
		if tr, ok := db.trees[name]; ok {
			tr.PrintVisual(tr.rootNode, 0)
			fmt.Println("OK")
		}
	case "PRINT", "MPRINT", "FPRINT", "LPRINT", "SPRINT", "QPRINT", "TPRINT":
		if arr, ok := db.arrays[name]; ok {
			fmt.Printf("M[%s]\nOK\n", arr.Dump())
		} else if fl, ok := db.flists[name]; ok {
			fmt.Printf("F[%s]\nOK\n", fl.Dump())
		} else if ll, ok := db.llists[name]; ok {
			fmt.Printf("L[%s]\nOK\n", ll.Dump())
		} else if st, ok := db.stacks[name]; ok {
			fmt.Printf("S[%s]\nOK\n", st.Dump())
		} else if q, ok := db.queues[name]; ok {
			fmt.Printf("Q[%s]\nOK\n", q.Dump())
		} else if tr, ok := db.trees[name]; ok {
			fmt.Printf("T[%s]\nOK\n", tr.DumpLevelOrder())
		}
	}

	if modified {
		db.SaveToFile(filePath)
	}
}
