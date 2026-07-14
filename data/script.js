alert("JS loaded");
document.getElementById("clockwise").onclick=function clockwise(){
    fetch("/clockwise")
}
document.getElementById("anticlockwise").onclick=function anticlockwise(){
    fetch("/anticlockwise");
}
document.getElementById("stop").onclick=function breaks(){
    fetch("/breaks");
}