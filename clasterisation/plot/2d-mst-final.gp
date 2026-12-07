reset

# ----- input / output -----
clusters_file = "../txt/clusters.txt"
mst_file      = "../txt/mst-grid.txt"
cones_file    = "../data.txt"
conf_file     = "../conf.txt"

set terminal pngcairo size 1400,1000 enhanced
set output "mst-grid-2d.png"

# ----- read cluster count -----
stats clusters_file using 3 nooutput
maxCluster = int(STATS_max)
clusterCount = maxCluster + 1

# ----- read rho from conf.txt; if missing, use 0 -----
rho_str = system(sprintf("awk -F= '/^[[:space:]]*rho[[:space:]]*=/{gsub(/[[:space:]]/,\"\",$2); print $2; exit}' %s", conf_file))
rho = (strlen(rho_str) > 0 ? real(rho_str) : 0.0)
if (rho > 0.999) rho = 0.999
if (rho < -0.999) rho = -0.999

# ----- appearance -----
set title sprintf("Kruskal 2: Spanning Forest and Clusters (2D), clusters: %d", clusterCount)
set xlabel "X"
set ylabel "Y"
set size ratio -1
set grid
unset key
set style fill empty

colors = "#2878B5 #E87430 #39A66A #aa0000 #adff2f #ff00ff #C49A28 #00ffff #ffff00 #663333 #993333"

# data.txt columns: x_center y_center radius height
# Gaussian sigma used in generation:
sigma(r,h) = r / (1.0 + h)
# draw, for example, a 2-sigma contour of the correlated Gaussian
ellipse_scale = 2.0
major(r,h) = ellipse_scale * sigma(r,h) * sqrt(1.0 + abs(rho))
minor(r,h) = ellipse_scale * sigma(r,h) * sqrt(1.0 - abs(rho))
angle_deg   = (rho >= 0 ? 45.0 : -45.0)

plot \
    mst_file using 1:2 with lines lw 0.8 lc rgb "#444444", \
    for [k=0:maxCluster] clusters_file \
        using (int($3)==k ? $1 : 1/0):(int($3)==k ? $2 : 1/0) \
        with points pt 7 ps 0.45 lc rgb word(colors, (k%11)+1), \
    cones_file using 1:2:(2.0*major($3,$4)):(2.0*minor($3,$4)):(angle_deg) with ellipses lw 1.2 lc rgb "#111111"

unset output
