#!/bin/bash

FILE="address.txt"

if [ ! -f "$FILE" ]; then
	touch "$FILE"
fi

val_phone(){
	[[ "$1" =~ ^[0-9]{10}$ ]]
}	

add_entry(){
	if [ ! -s "$FILE" ]; then
		id=1
	else
		last_id=$(tail -n 1 "$FILE" | cut -d ';' -f1)
		id=$((last_id + 1))	
	fi
	
	read -p "Enter name: " name
	read -p "Enter phone: " phone
	if ! val_phone "$phone"; then
		echo "Invalid phone number"
		return
	fi
	
		
	echo "${id};${name};${phone}" >> "$FILE"	
	echo "Record updated successfully"
}

search_entry(){
	echo
	read -p "ENter name or id to search: " key
	result=$(grep -i "$key" "$FILE")
	if [ -n "$result" ]; then
		echo
		echo "Record found: "
		echo "$result"
	else
		echo "Record not found"
	fi		
}

delete_record(){
	echo
	read -p "Enter name or id to delete: " key
	if grep -iq "$key" "$FILE"; then
		grep -iv "$key" "$FILE" > temp.txt
		mv temp.txt "$FILE"
		echo "Record deleted successfully"
	else
		echo "No matching record found"
	fi		
}

display(){
	echo
	if [ -s "$FILE" ]; then
		echo "=============="
		echo "	Address book records"
		echo "=============="
		column -t -s ";" "$FILE"
		echo "=============="
	else
		echo "No records found"
	fi		
}


while true
do
	echo "============"
	echo "Address book menu"
	echo "============"
	echo "1. Search Address Book"
    echo "2. Add Address Entry"
    echo "3. Remove Address Entry"
    echo "4. Display All Entries"
    echo "5. Quit"
    echo "=============================="
    read -p "ENter your choice: " choice
    
    case $choice in
    	1)search_entry ;;
    	2)add_entry ;;
    	3)delete_record ;;
    	4)display ;;
    	5)echo "Exiting..."; exit 0;;
    	*)echo "Invalid choice"
    esac
done    	



















