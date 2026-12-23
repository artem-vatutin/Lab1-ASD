package main

import "strings"

type DynVector struct {
	items []string
}

func (v *DynVector) Append(val string) {
	v.items = append(v.items, val)
}

func (v *DynVector) InsertAt(idx int, val string) bool {
	if idx < 0 || idx > len(v.items) {
		return false
	}
	v.items = append(v.items, "")
	copy(v.items[idx+1:], v.items[idx:])
	v.items[idx] = val
	return true
}

func (v *DynVector) GetAt(idx int) string {
	if idx < 0 || idx >= len(v.items) {
		return "ERR_OUT_OF_RANGE"
	}
	return v.items[idx]
}

func (v *DynVector) ReplaceAt(idx int, val string) bool {
	if idx < 0 || idx >= len(v.items) {
		return false
	}
	v.items[idx] = val
	return true
}

func (v *DynVector) RemoveAt(idx int) bool {
	if idx < 0 || idx >= len(v.items) {
		return false
	}
	v.items = append(v.items[:idx], v.items[idx+1:]...)
	return true
}

func (v *DynVector) Length() int {
	return len(v.items)
}

func (v *DynVector) Dump() string {
	return strings.Join(v.items, " ")
}
