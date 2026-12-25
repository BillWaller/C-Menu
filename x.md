```bash
read -p "Enter an option: " option
case $option in
1)
    echo "You chose option 1: $option"
    ;;
2)
    echo "You chose option 2: $option"
    ;;
*)
    echo "Invalid option: " $option
    exit
    ;;
esac
```
