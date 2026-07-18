#!/bin/sh

if [ $# -ne 2 ]
then
    echo "Usage: $0 <writefile> <writestr>"
    exit 1
fi

writefile=$1
writestr=$2

writepath=$(dirname $writefile)
mkdir -p $writepath
touch $writefile

if [ $? -ne 0 ]
then
    echo "Couldn't create file $writefile"
    exit 1
fi

echo $writestr >> $writefile