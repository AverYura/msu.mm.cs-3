set terminal pngcairo size 1100,800 enhanced
set output 'kmeans.png'

set title 'K-means clustering'
set xlabel 'X'
set ylabel 'Y'
set size ratio -1
set grid

set palette rgbformulae 33,13,10

plot '../txt/kmeans-clusters.txt' using 1:2:3 \
         with points pt 7 ps 0.7 palette notitle, \
     '../txt/kmeans-centers.txt' using 1:2 \
         with points pt 2 ps 2 lw 3 lc rgb 'black' \
         title 'Centers'
