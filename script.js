const canvas = ducument.getElementById('canvas');
const ctx = canvas.getContext('2d');
function darwFabric(){
    ctx.fillStyle = '#ddd';
    ctx.fillRect(0.0.canvas.width,canvas.height);
}

function ripFabric(){
    ctx.save();
    ctx.beginPath();
    ctx.moveTo(100,100);    /*可改*/
    ctx.lineTo(200,50);
    ctx.lineTo(300.150);
    ctx.closePath();
    ctx.clip();
    darwFabric();
    ctx.restore();
}

let rioProgress=0;
function animateRip(){
    ctx.clwarRect(0,0,canvas.width,canvas.height);
    ripProgress+=1;
    ripFabric();
    if(ripProgress<100){
        requestAnimationFrame(animateRipteRip);
    }
}
animateRip();
