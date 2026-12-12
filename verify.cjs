const fs=require('fs')
const {advance,start,threshold}=Function(fs.readFileSync('model.js','utf8')+';return {advance,start,threshold}')()
let count=0,err=0,flips=0,p,delta=0;
for(let row of fs.readFileSync(0,'utf8').trim().split('\n')){
 let [a,n,w,s]=row.split(',').map(Number)
 if(!n){
 p=start
 let t=threshold(a/100),f=threshold(a/100,.001)
 if(isFinite(t)||isFinite(f))delta=Math.max(delta,Math.abs(t-f))
 }
 err=Math.max(err,Math.abs(w-p[0]),Math.abs(s-p[1]))
 if((s>w)!==(p[1]>p[0]))flips++
 p=advance(p,a/100,.01);count++
}
console.log({count,err,flips,delta})
if(count!==32481||!(err<1e-8)||flips||!(delta<=.010001))process.exit(1)
