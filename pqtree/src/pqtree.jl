if !isdefined(Main,:ldpqtree) ldpqtree=false end 

using Libdl
libpctree=find_library(["libPCTree"],[ENV["PCTree"]*"/build-debug"])
isempty(libpctree) && error("no library PCtree")

hdlpctree = dlopen(libpctree,Libdl.RTLD_GLOBAL) # RTLD_GLOBAL for references in module PQTree
println(libpctree," ",hdlpctree)

if ldpqtree #fails if undefined references
   libpqtree=find_library(["libPQTree"],[ENV["PQTree"]*"/"])
   println(ENV["PQTree"],libpqtree)
   isempty(libpqtree) && @warn("no library PQtree")

   hdlpqtree = dlopen(libpqtree)
   println(hdlpqtree)
end 
module pq_tree
       using CxxWrap
       defmod= "define_julia_module_pqtree"
       libpq()=joinpath(ENV["PQTree"],"libPQTree.so")
       defmod= "define_julia_module_pqtree"
       println(libpq, " ", defmod)
       @wrapmodule libpq defmod
       pqt=PQTree(4)
       firstEmbedding(pqt)
       while true
       	     perm=currentLeafOrder(pqt,true);
	     println(perm)
      	     if !nextEmbedding(pqt) break end
       end
       pqt=nothing #force ~PQTree 
       pqt=PQTree(5)
        firstEmbedding(pqt)
       while true
       	     perm=currentLeafOrder(pqt,true);
	     println(perm)
      	     if !nextEmbedding(pqt) break end
       end
       pqt=nothing #force ~PQTree 
end

if ldpqtree
   dlclose(hdlpqtree)
end
println("unload PCTree library")
dlclose(hdlpctree)

