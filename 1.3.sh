#!/bin/bash
# ============================================
# Address Book Script (Bash)
# Fields: ID:Name:Address:Phone
# Auto-increment ID version
# ============================================

FILE="address.txt"

# Create file if not exists
if [ ! -f "$FILE" ]; then
    touch "$FILE"
fi

# Function: Validate phone number (10 digits)
validate_phone() {
    [[ "$1" =~ ^[0-9]{10}$ ]]
}

# Function: Auto-generate next ID
generate_id() {
    if [ ! -s "$FILE" ]; then
        echo 1
    else
        last_id=$(tail -n 1 "$FILE" | cut -d ':' -f1)
        echo $((last_id + 1))
    fi
}

# Function: Add new entry
add_entry() {
    echo
    id=$(generate_id)
    echo "Generated ID: $id"
    read -p "Enter Name: " name
    read -p "Enter Address: " addr
    read -p "Enter Phone (10 digits): " phone

    if ! validate_phone "$phone"; then
        echo "Invalid phone number! Must be 10 digits."
        return
    fi

    echo "${id}:${name}:${addr}:${phone}" >> "$FILE"
    echo "✅ Record added successfully!"
}

# Function: Search a record
search_entry() {
    echo
    read -p "Enter Name or ID to search: " key
    result=$(grep -i "$key" "$FILE")
    if [ -n "$result" ]; then
        echo
        echo "📋 Record(s) found:"
        echo "---------------------------------------------"
        echo "$result" | column -t -s ":"
        echo "---------------------------------------------"
    else
        echo "❌ No matching record found!"
    fi
}

# Function: Delete a record
delete_entry() {
    echo
    read -p "Enter Name or ID to delete: " key
    if grep -iq "$key" "$FILE"; then
        grep -iv "$key" "$FILE" > temp.txt
        mv temp.txt "$FILE"
        echo "🗑️ Record deleted successfully!"
    else
        echo "❌ Record not found!"
    fi
}

# Function: Edit an existing record
edit_entry() {
    echo
    read -p "Enter Name or ID to edit: " key
    record=$(grep -i "$key" "$FILE")
    if [ -z "$record" ]; then
        echo "❌ Record not found!"
        return
    fi

    old_id=$(echo "$record" | cut -d ':' -f1)
    old_name=$(echo "$record" | cut -d ':' -f2)
    old_addr=$(echo "$record" | cut -d ':' -f3)
    old_phone=$(echo "$record" | cut -d ':' -f4)

    echo
    echo "Existing Record:"
    echo "$record" | column -t -s ":"

    echo
    read -p "Enter new Name (or press Enter to keep '$old_name'): " name
    read -p "Enter new Address (or press Enter to keep '$old_addr'): " addr
    read -p "Enter new Phone (or press Enter to keep '$old_phone'): " phone

    name=${name:-$old_name}
    addr=${addr:-$old_addr}
    phone=${phone:-$old_phone}

    if ! validate_phone "$phone"; then
        echo "Invalid phone number! Edit cancelled."
        return
    fi

    # Replace record
    grep -iv "$key" "$FILE" > temp.txt
    echo "${old_id}:${name}:${addr}:${phone}" >> temp.txt
    mv temp.txt "$FILE"
    echo "✅ Record updated successfully!"
}

# Function: Display all records
display() {
    echo
    if [ -s "$FILE" ]; then
        echo "============================================="
        echo "ID   Name        Address        Phone"
        echo "---------------------------------------------"
        column -t -s ":" "$FILE"
        echo "============================================="
    else
        echo "⚠️ No records to display!"
    fi
}

# =============================
# MAIN MENU LOOP
# =============================
while true
do
    echo
    echo "========== ADDRESS BOOK MENU =========="
    echo "1) Display All Records"
    echo "2) Add Entry"
    echo "3) Search Entry"
    echo "4) Delete Entry"
    echo "5) Edit Entry"
    echo "6) Exit"
    echo "======================================="
    read -p "Enter your choice [1-6]: " choice

    case $choice in
        1) display ;;
        2) add_entry ;;
        3) search_entry ;;
        4) delete_entry ;;
        5) edit_entry ;;
        6) echo "👋 Exiting Address Book..."; exit 0 ;;
        *) echo "⚠️ Invalid choice! Try again." ;;
    esac
done

