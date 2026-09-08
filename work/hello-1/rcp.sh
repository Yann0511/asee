if [ $# -eq 0 ]
then
	echo "Argument required"
else
	scp -P 10022 $1 asee@localhost:
fi

