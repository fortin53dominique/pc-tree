# Load the pq_tree module: as a package when it is installed (Pkg.develop),
# otherwise from the source folder next to this file.
if Base.find_package("pq_tree") !== nothing
    using pq_tree
else
    include(joinpath(@__DIR__, "..", "src", "pq_tree.jl"))
    using .pq_tree
end
using CxxWrap
using Dates
ymd=today()
suffix="."*string(day(ymd))*"_"*string(month(ymd))*"_"*string(year(ymd))

include(joinpath(@__DIR__, "..", "src", "robinson.jl"))
using LinearAlgebra
using Random
m=missing
s12=[
 0 4 4 4 6 m 6 m m m m m;
 4 0 2 m m 4 m 6 6 m 6 m;
 4 2 0 1 4 4 4 5 5 6 6 6;
 4 m 1 0 4 4 4 5 5 6 m m;
 6 m 4 4 0 2 m 3 3 3 6 6;
 m 4 4 4 2 0 m 3 3 m 6 6;
 6 m 4 4 m m 0 2 2 2 6 6;
 m 6 5 5 3 3 2 0 m 1 m m;
 m 6 5 5 3 3 2 m 0 1 m m;
 m m 6 6 3 m 2 1 1 0 m m;
 m 6 6 m 6 6 6 m m m 0 2;
 m m 6 m 6 6 6 m m m 2 0]
p12=randcycle(size(s12,2))
#p12=[8,  6,  12,  5,  10,  4,  2,  9,  11,  1,  3,  7]
invp12=pq_tree.inv(p12)
scrbl12=s12[p12,p12]
r19=[
  0  1  1  2  3  5  6  m  6  7  9  9 11 11 11 11 11 11 11;
  1  0  1  2  3  3  5  5  6  7  7  9 11  m 11  m  m 11 11;
  1  1  0  2  3  3  5  5  6  7  7  9  m  m 11  m 11  m  m;
  2  2  2  0  1  2  m  m  5  6  6  6 11  m 11  m 11  m 11;
  3  3  3  1  0  2  4  4  4  6  6  6  8 10 10 11 11 11 11;
  5  3  3  2  2  0  4  4  4  5  6  6  8  9  9  9 10 11 11;
  6  5  5  m  4  4  0  1  3  4  6  6  8  8  8  8 10 10 11;
  m  5  5  m  4  4  1  0  2  4  6  6  7  7  7  8  9 10 10;
  6  6  6  5  4  4  3  2  0  4  6  6  7  7  7  8  9 10 10;
  7  7  7  6  6  5  4  4  4  0  3  3  3  4  6  8  9 10 10;
  9  7  7  6  6  6  6  6  6  3  0  2  3  4  5  8  9  9 10;
  9  9  9  6  6  6  6  6  6  3  2  0  3  4  4  8  8  9  9;
 11 11  m 11  8  8  8  7  7  3  3  3  0  1  2  8  8  8  8;
 11  m  m  m 10  9  8  7  7  4  4  4  1  0  2  2  6  7  7;
 11 11 11 11 10  9  8  7  7  6  5  4  2  2  0  1  6  6  7;
 11  m  m  m 11  9  8  8  8  8  8  8  8  2  1  0  5  5  5;
 11  m 11 11 11 10 10  9  9  9  9  8  8  6  6  5  0  1  3;
 11 11  m  m 11 11 10 10 10 10  9  9  8  7  6  5  1  0  2;
 11 11  m 11 11 11 11 10 10 10 10  9  8  7  7  5  3  2  0]


q19=randcycle(size(r19,2))
#q19=[14, 4, 5, 8, 18, 16, 6, 15, 3, 7, 13, 1, 12, 10, 19, 2, 11, 17, 9]
q19=[2, 7, 1, 17, 12, 14, 15, 4, 11, 16, 19, 9, 10, 5, 18, 3, 6, 8, 13]
invq19=pq_tree.inv(q19)
t19=r19[q19,q19]
#out=open("out/t19"*suffix,"w")
#redirect_stdout(out)
ext,cnt=pivots(t19;maxi=true);

edges=strictTriple(t19)
error("todo")

value2columns,pqts,inters,success=mat2PQ(t19)

map(p->println(indexRooted(p)),pqts)
println("=========on the fly intersections========")
map(p->println(indexRooted(p)),inters)
println(success)

#close(out)
