#!/bin/bash
# ============================================
# FILE MANAGEMENT PROGRAM (BASH)
# ============================================

# Function to test if file exists
test_file() {
    echo
    read -p "Enter filename to check: " fname
    if [ -f "$fname" ]; then
        echo "✅ File '$fname' exists."
    else
        echo "❌ File '$fname' does not exist."
    fi
}

# Function to read a file
read_file() {
    echo
    read -p "Enter filename to read: " fname
    if [ -f "$fname" ]; then
        echo "-------- File Contents --------"
        cat "$fname"
        echo "-------------------------------"
    else
        echo "❌ File '$fname' not found."
    fi
}

# Function to delete a file
delete_file() {
    echo
    read -p "Enter filename to delete: " fname
    if [ -f "$fname" ]; then
        rm "$fname"
        echo "🗑️ File '$fname' deleted successfully."
    else
        echo "❌ File '$fname' not found."
    fi
}

# Function to display all files in current directory
list_files() {
    echo
    echo "📂 Files in current directory:"
    echo "------------------------------"
    ls -1
    echo "------------------------------"
}

# Main menu loop
while true
do
    echo
    echo "========== FILE MANAGEMENT MENU =========="
    echo "1) Test if file exists"
    echo "2) Read a file"
    echo "3) Delete a file"
    echo "4) Display list of files"
    echo "5) Exit"
    echo "=========================================="
    read -p "Enter your choice [1-5]: " choice

    case $choice in
        1) test_file ;;
        2) read_file ;;
        3) delete_file ;;
        4) list_files ;;
        5) echo "👋 Exiting File Management Program..."; exit 0 ;;
        *) echo "⚠️ Invalid choice! Please try again." ;;
    esac
done

