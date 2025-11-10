#!/bin/bash

FILE="phonebook.txt"

if [ ! -f "$FILE" ]; then
	touch "$FILE"
fi

val_phone(){
	[[ "$1" =~ [0-9]{10}$ ]]
}	

add_entry(){
	echo
	read -p "Enter first name: " fname
	read -p "Enter last name: " lname
	read -p "Enter phone number: " phone
	
	if ! val_phone "$phone"; then
		echo "Invalid phone number"
		return
	fi
	
	echo -e "${fname}\t${lname}\t${phone}" >> "$FILE"
	echo "Records updated successfully"	
	display
}

search_entry(){
	echo
	read -p "Enter name or phone to search: " key
	result=$(grep -i "$key" "$FILE")
	if [ -n "$result" ]; then
		echo
		echo "Record found: "
		echo -e "Firstname\tLastname\tPhone"
		echo "$result" | column -t -s $'\t'
	else
		echo "Record not found"
	fi		
}

delete_entry(){
	echo
	read -p "Enter first name or last name to delete: " key
	if grep -iq "$key" "$FILE"; then
		grep -iv "$key" "$FILE" > temp.txt
		mv temp.txt "$FILE"
		echo "Entry deleted successfully"
		display
	else
		echo "Record not found"
	fi		
}

display(){
	echo
	if [ -s "$FILE" ]; then
		echo "=============="
		echo -e "Firstname\tLastname\tPhone"
		echo "------------------"
		column -t -s $'\t' "$FILE"
	else
		echo "No records to display"
	fi		
}

sort_phonebook(){
	echo
	if [ -s "$FILE" ]; then
		sort -f -t $'\t' -k2,2 -k1,1 "$FILE" -o "$FILE"
		echo "Phonebook sorted by last name"
		display
	else
		echo "Phonebook is empty"
	fi		
}

while true
do
	echo "=========="
	echo "Phone Book Menu"
	echo "1) Display"
	echo "2) Add"
	echo "3) Search"
	echo "4) Delete"
	echo "5) Sort"
	echo "6) Exit"
	read -p "Enter your choice: " choice
	
	case $choice in
		1) display ;;
		2) add_entry ;;
		3) search_entry ;;
		4) delete_entry ;;
		5) sort_phonebook ;;
		6) echo "Exiting..."; exit 0 ;;
		*) echo "Enter valid choice"
	esac
done		



















