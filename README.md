<h1 align="center">Snake Xenzia</h1>


<h2>Overview</h2>
<p>
This project is a simple yet fully functional Snake Game built in pure C language. 
The game runs on the console and uses basic C features such as arrays, loops, and file handling. 
It also saves and loads high scores using a local <code>highscore.txt</code> file.
</p>



<h2>Features</h2>
<ul>
  <li>Classic snake movement with <b>W, A, S, D</b> keys.</li>
  <li>Random fruit generation and score tracking.</li>
  <li>Dynamic snake length increase after eating fruits.</li>
  <li>Collision detection with walls and snake’s own body.</li>
  <li>Persistent <b>High Score</b> system (saved to file).</li>
  <li>Simple, readable console-based UI with ASCII graphics.</li>
</ul>



<h2>File Structure</h2>
<pre>
snakeg.c            → Main source file containing game logic.
highscore.txt        → Text file for storing the highest score.
README.html          → This documentation file.
</pre>



<h2>How to Compile and Run</h2>

<ol>
  <li>Make sure you are using a <b>Windows environment</b> or compiler that supports <code>conio.h</code> and <code>windows.h</code>.</li>
  <li>Open a terminal or command prompt in the project directory.</li>
  <li>Compile the program using:
    <pre><code>gcc snakeg.c -o snakeg.exe</code></pre>
  </li>
  <li>Run the game:
    <pre><code>snakeg.exe</code></pre>
  </li>
</ol>



<h2>Controls</h2>
<ul>
  <li><b>W</b> → Move Up</li>
  <li><b>S</b> → Move Down</li>
  <li><b>A</b> → Move Left</li>
  <li><b>D</b> → Move Right</li>
  <li><b>Q</b> → Quit</li>
</ul>



<h2>Game Logic Summary</h2>
<ol>
  <li>Game initializes and reads high score from file hiscore.txt</li>
  <li>User selects from menu: <b>Play / Rules / Exit</b>.</li>
  <li>During play:
    <ul>
      <li>Snake moves continuously based on user input.</li>
      <li>Fruit appears randomly on board.</li>
      <li>Eating a fruit increases length and score.</li>
      <li>Collision with wall or itself ends the game.</li>
    </ul>
  </li>
  <li>At Game Over, high score updates if beaten.</li>
</ol>



<h2>Author</h2>
<p>
Developed by
<ul>
  <li><b>Pavan Nandan</b></li>
  <li><b>Pradyun Kumar</b></li>
</ul>
<p>
Feel free to connect or contribute improvements!
</p>

<p align="center">
  Star this repository if you found it helpful!
</p>
