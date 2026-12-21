#! /bin/sh

NAME=xv6-2020
docker build -t $NAME . && \
docker run --rm -it \
  --name $NAME \
  -v "$HOME/projects/xv6-labs-2020:/work" \
  xv6-2020

