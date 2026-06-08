#include <stdio.h>
#include <math.h>
#define EPSILON 0.001
#define N 5
#define X 10   

//cluster printing function
void printClusters(double Cluster1x ,double Cluster1y, double Cluster2x,double Cluster2y, double Cluster3x,double Cluster3y) {
    printf("Cluster 1: %lf, %lf, ", Cluster1x, Cluster1y);
    printf("Cluster 2: %lf, %lf, ", Cluster2x, Cluster2y);
    printf("Cluster 3: %lf, %lf\n", Cluster3x, Cluster3y);  
}
// calculation for distance point and cluster function
double calculateDistance(double pointX, double pointY, double clusterX, double clusterY) {
    return sqrt((pointX - clusterX) * (pointX - clusterX) + (pointY - clusterY) * (pointY - clusterY));
}
// decider for point 
int decideCluster(double pointX, double pointY , double c1x, double c1y, double  c2x,double  c2y,double  c3x, double c3y){
    double d1= calculateDistance(pointX , pointY ,c1x, c2y);
    double d2 = calculateDistance(pointX, pointY, c2x, c2y);
    double d3 = calculateDistance(pointX, pointY, c3x, c3y);

    double min1 = d1, min2 = d2;
    int cluster = 1;

    if (d2 < min1) { 
        min1 = d2; min2 = d1; cluster = 2;
         }
    if (d3 < min1) { 
        min2 = min1; min1 = d3; cluster = 3; 
        }

    // Calculate the percentage difference
    if ((min2 - min1) / (min1 + EPSILON) * 100 >= X) {
        printf("Point %.2f, %.2f was included in Cluster %d\n", pointX, pointY, cluster);
        return cluster;
    } else {
        printf("Point %.2f, %.2f was discarded.\n", pointX, pointY);
        return 0;
    }
}

int main() {
    double cluster1x, cluster1y;
    double cluster2x, cluster2y;
    double cluster3x, cluster3y;
    double pointX, pointY;
    int i, cluster_chooser;

    printf("Give center of cluster 1: ");
    scanf("%lf %lf", &cluster1x, &cluster1y); 

    printf("Give center of cluster 2: ");
    scanf("%lf %lf", &cluster2x, &cluster2y);

    printf("Give center of cluster 3: ");
    scanf("%lf %lf", &cluster3x, &cluster3y);

    printClusters(cluster1x, cluster1y, cluster2x, cluster2y, cluster3x, cluster3y);

    for(i=0; i<N ; i++){
        printf("Enter point %d (x y): ", i + 1);
        scanf("%lf %lf", &pointX, &pointY);
       
        cluster_chooser = decideCluster(pointX, pointY, cluster1x, cluster1y, cluster2x, cluster2y, cluster3x, cluster3y);
        
    }

    return 0;
}