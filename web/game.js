// Dungeon Pixels - Browser Edition
// Complete retro RPG game engine in JavaScript

class DungeonPixelsGame {
    constructor() {
        this.canvas = document.getElementById('gameCanvas');
        this.ctx = this.canvas.getContext('2d');
        
        // Game constants
        this.SCREEN_WIDTH = 800;
        this.SCREEN_HEIGHT = 600;
        this.TILE_SIZE = 32;
        
        // Game state
        this.gameState = 'MENU'; // MENU, PLAYING, VICTORY, GAME_OVER
        this.currentLevel = 0;
        this.lastTime = 0;
        
        // Player
        this.player = {
            x: 100,
            y: 100,
            health: 100,
            maxHealth: 100,
            score: 0,
            direction: 'DOWN',
            attacking: false,
            attackTimer: 0,
            speed: 150
        };
        
        // Enemies
        this.enemies = [];
        
        // Map walls
        this.walls = [];
        
        // Input handling
        this.keys = {};
        this.setupEventListeners();
        
        // Initialize game
        this.generateLevel();
        this.spawnEnemies();
        
        // Start game loop
        this.gameLoop();
    }
    
    setupEventListeners() {
        document.addEventListener('keydown', (e) => {
            this.keys[e.code] = true;
            
            if (e.code === 'Enter') {
                if (this.gameState === 'MENU') {
                    this.startGame();
                }
            } else if (e.code === 'Escape') {
                this.gameState = 'MENU';
                this.updateUI();
            } else if (e.code === 'Space') {
                e.preventDefault();
                this.playerAttack();
            }
        });
        
        document.addEventListener('keyup', (e) => {
            this.keys[e.code] = false;
        });
    }
    
    startGame() {
        this.gameState = 'PLAYING';
        this.currentLevel = 0;
        this.player.health = this.player.maxHealth;
        this.player.score = 0;
        this.player.x = 100;
        this.player.y = 100;
        this.generateLevel();
        this.spawnEnemies();
        this.updateUI();
    }
    
    generateLevel() {
        this.walls = [];
        const wallCount = 10 + this.currentLevel * 5;
        
        for (let i = 0; i < wallCount; i++) {
            const x = Math.floor(Math.random() * (this.SCREEN_WIDTH / this.TILE_SIZE)) * this.TILE_SIZE;
            const y = Math.floor(Math.random() * (this.SCREEN_HEIGHT / this.TILE_SIZE)) * this.TILE_SIZE;
            
            this.walls.push({
                x: x,
                y: y,
                width: this.TILE_SIZE,
                height: this.TILE_SIZE
            });
        }
    }
    
    spawnEnemies() {
        this.enemies = [];
        const enemyCount = 3 + this.currentLevel;
        const enemyTypes = ['BANDIT', 'SKELETON', 'BAT', 'WIZARD'];
        
        for (let i = 0; i < enemyCount; i++) {
            const type = enemyTypes[Math.floor(Math.random() * enemyTypes.length)];
            const enemy = {
                x: Math.random() * (this.SCREEN_WIDTH - this.TILE_SIZE),
                y: Math.random() * (this.SCREEN_HEIGHT - this.TILE_SIZE),
                type: type,
                alive: true,
                aiTimer: 0,
                speed: 30 + Math.random() * 20
            };
            
            // Set health based on type
            switch(type) {
                case 'BANDIT': enemy.health = 30; break;
                case 'SKELETON': enemy.health = 50; break;
                case 'BAT': enemy.health = 20; break;
                case 'WIZARD': enemy.health = 100; break;
            }
            
            this.enemies.push(enemy);
        }
    }
    
    handleInput(deltaTime) {
        if (this.gameState !== 'PLAYING') return;
        
        let moveX = 0;
        let moveY = 0;
        
        if (this.keys['KeyW'] || this.keys['ArrowUp']) {
            moveY = -this.player.speed * deltaTime;
            this.player.direction = 'UP';
        }
        if (this.keys['KeyS'] || this.keys['ArrowDown']) {
            moveY = this.player.speed * deltaTime;
            this.player.direction = 'DOWN';
        }
        if (this.keys['KeyA'] || this.keys['ArrowLeft']) {
            moveX = -this.player.speed * deltaTime;
            this.player.direction = 'LEFT';
        }
        if (this.keys['KeyD'] || this.keys['ArrowRight']) {
            moveX = this.player.speed * deltaTime;
            this.player.direction = 'RIGHT';
        }
        
        // Test movement bounds
        const newX = this.player.x + moveX;
        const newY = this.player.y + moveY;
        
        if (this.isWalkable(newX, newY)) {
            this.player.x = newX;
            this.player.y = newY;
        }
    }
    
    isWalkable(x, y) {
        // Check screen bounds
        if (x < 0 || y < 0 || x + this.TILE_SIZE > this.SCREEN_WIDTH || y + this.TILE_SIZE > this.SCREEN_HEIGHT) {
            return false;
        }
        
        // Check wall collision
        for (const wall of this.walls) {
            if (this.checkCollision(
                {x: x, y: y, width: this.TILE_SIZE, height: this.TILE_SIZE},
                wall
            )) {
                return false;
            }
        }
        
        return true;
    }
    
    checkCollision(rect1, rect2) {
        return rect1.x < rect2.x + rect2.width &&
               rect1.x + rect1.width > rect2.x &&
               rect1.y < rect2.y + rect2.height &&
               rect1.y + rect1.height > rect2.y;
    }
    
    playerAttack() {
        if (this.gameState !== 'PLAYING' || this.player.attacking) return;
        
        this.player.attacking = true;
        this.player.attackTimer = 0.3;
        
        // Check attack collision with enemies
        const attackRange = 20;
        const attackBounds = {
            x: this.player.x - attackRange,
            y: this.player.y - attackRange,
            width: this.TILE_SIZE + attackRange * 2,
            height: this.TILE_SIZE + attackRange * 2
        };
        
        for (const enemy of this.enemies) {
            if (enemy.alive && this.checkCollision(attackBounds, {
                x: enemy.x, y: enemy.y, 
                width: this.TILE_SIZE, height: this.TILE_SIZE
            })) {
                enemy.health -= 25;
                if (enemy.health <= 0) {
                    enemy.alive = false;
                    this.player.score += 50;
                }
            }
        }
        
        this.updateUI();
    }
    
    updateEnemies(deltaTime) {
        for (const enemy of this.enemies) {
            if (!enemy.alive) continue;
            
            enemy.aiTimer += deltaTime;
            
            // Simple AI - move towards player
            if (enemy.aiTimer > 1.0) {
                const dx = this.player.x - enemy.x;
                const dy = this.player.y - enemy.y;
                const distance = Math.sqrt(dx * dx + dy * dy);
                
                if (distance > 0 && distance < 200) {
                    const moveDistance = enemy.speed * deltaTime;
                    enemy.x += (dx / distance) * moveDistance;
                    enemy.y += (dy / distance) * moveDistance;
                }
                
                enemy.aiTimer = 0;
            }
            
            // Check collision with player
            if (this.checkCollision(
                {x: this.player.x, y: this.player.y, width: this.TILE_SIZE, height: this.TILE_SIZE},
                {x: enemy.x, y: enemy.y, width: this.TILE_SIZE, height: this.TILE_SIZE}
            )) {
                this.player.health -= 20 * deltaTime; // Continuous damage
                if (this.player.health <= 0) {
                    this.gameState = 'GAME_OVER';
                    this.updateUI();
                }
            }
        }
    }
    
    update(deltaTime) {
        if (this.gameState !== 'PLAYING') return;
        
        // Update player attack timer
        if (this.player.attacking) {
            this.player.attackTimer -= deltaTime;
            if (this.player.attackTimer <= 0) {
                this.player.attacking = false;
            }
        }
        
        this.updateEnemies(deltaTime);
        
        // Check victory condition
        const aliveEnemies = this.enemies.filter(enemy => enemy.alive);
        if (aliveEnemies.length === 0) {
            this.currentLevel++;
            if (this.currentLevel >= 3) {
                this.gameState = 'VICTORY';
                this.updateUI();
            } else {
                // Next level
                this.generateLevel();
                this.spawnEnemies();
                this.player.x = 100;
                this.player.y = 100;
            }
        }
    }
    
    render() {
        // Clear screen
        this.ctx.fillStyle = '#000000';
        this.ctx.fillRect(0, 0, this.SCREEN_WIDTH, this.SCREEN_HEIGHT);
        
        if (this.gameState === 'MENU') {
            this.renderMenu();
        } else if (this.gameState === 'PLAYING') {
            this.renderGame();
        } else if (this.gameState === 'VICTORY') {
            this.renderVictory();
        } else if (this.gameState === 'GAME_OVER') {
            this.renderGameOver();
        }
    }
    
    renderMenu() {
        this.ctx.fillStyle = '#f39c12';
        this.ctx.font = '48px Courier New';
        this.ctx.textAlign = 'center';
        this.ctx.fillText('DUNGEON PIXELS', this.SCREEN_WIDTH/2, 200);
        
        this.ctx.fillStyle = '#ecf0f1';
        this.ctx.font = '24px Courier New';
        this.ctx.fillText('Press ENTER to start', this.SCREEN_WIDTH/2, 300);
        
        this.ctx.font = '16px Courier New';
        this.ctx.fillText('WASD/Arrows: Move | Space: Attack', this.SCREEN_WIDTH/2, 350);
    }
    
    renderGame() {
        // Render walls (green)
        this.ctx.fillStyle = '#27ae60';
        for (const wall of this.walls) {
            this.ctx.fillRect(wall.x, wall.y, wall.width, wall.height);
        }
        
        // Render player (blue)
        this.ctx.fillStyle = '#3498db';
        this.ctx.fillRect(this.player.x, this.player.y, this.TILE_SIZE, this.TILE_SIZE);
        
        // Render attack indicator
        if (this.player.attacking) {
            this.ctx.strokeStyle = '#f1c40f';
            this.ctx.lineWidth = 3;
            this.ctx.strokeRect(
                this.player.x - 10, 
                this.player.y - 10, 
                this.TILE_SIZE + 20, 
                this.TILE_SIZE + 20
            );
        }
        
        // Render enemies
        for (const enemy of this.enemies) {
            if (!enemy.alive) continue;
            
            switch (enemy.type) {
                case 'BANDIT':
                    this.ctx.fillStyle = '#8b4513'; // Brown
                    break;
                case 'SKELETON':
                    this.ctx.fillStyle = '#ffffff'; // White
                    break;
                case 'BAT':
                    this.ctx.fillStyle = '#404040'; // Gray
                    break;
                case 'WIZARD':
                    this.ctx.fillStyle = '#9b59b6'; // Purple
                    break;
            }
            
            this.ctx.fillRect(enemy.x, enemy.y, this.TILE_SIZE, this.TILE_SIZE);
        }
    }
    
    renderVictory() {
        this.ctx.fillStyle = '#27ae60';
        this.ctx.font = '48px Courier New';
        this.ctx.textAlign = 'center';
        this.ctx.fillText('VICTORY!', this.SCREEN_WIDTH/2, 250);
        
        this.ctx.fillStyle = '#f1c40f';
        this.ctx.font = '24px Courier New';
        this.ctx.fillText('Kingdom Saved!', this.SCREEN_WIDTH/2, 300);
        
        this.ctx.fillStyle = '#ecf0f1';
        this.ctx.font = '18px Courier New';
        this.ctx.fillText(`Final Score: ${this.player.score}`, this.SCREEN_WIDTH/2, 350);
    }
    
    renderGameOver() {
        this.ctx.fillStyle = '#e74c3c';
        this.ctx.font = '48px Courier New';
        this.ctx.textAlign = 'center';
        this.ctx.fillText('GAME OVER', this.SCREEN_WIDTH/2, 250);
        
        this.ctx.fillStyle = '#ecf0f1';
        this.ctx.font = '24px Courier New';
        this.ctx.fillText('Press ESC for menu', this.SCREEN_WIDTH/2, 300);
    }
    
    updateUI() {
        document.getElementById('health').textContent = Math.max(0, Math.floor(this.player.health));
        document.getElementById('score').textContent = this.player.score;
        document.getElementById('level').textContent = this.currentLevel + 1;
        
        const statusElement = document.getElementById('gameStatus');
        switch (this.gameState) {
            case 'MENU':
                statusElement.textContent = 'Press ENTER to start your adventure!';
                statusElement.className = 'game-status menu';
                break;
            case 'PLAYING':
                statusElement.textContent = `Level ${this.currentLevel + 1}: ${this.getLevelName()}`;
                statusElement.className = 'game-status playing';
                break;
            case 'VICTORY':
                statusElement.textContent = 'Victory! Kingdom saved!';
                statusElement.className = 'game-status victory';
                break;
            case 'GAME_OVER':
                statusElement.textContent = 'Game Over! Press ESC to try again';
                statusElement.className = 'game-status game-over';
                break;
        }
    }
    
    getLevelName() {
        const levels = ['Village', 'Dark Forest', 'Evil Dungeon'];
        return levels[this.currentLevel] || 'Unknown';
    }
    
    gameLoop(timestamp = 0) {
        const deltaTime = (timestamp - this.lastTime) / 1000;
        this.lastTime = timestamp;
        
        this.handleInput(deltaTime);
        this.update(deltaTime);
        this.render();
        
        requestAnimationFrame((time) => this.gameLoop(time));
    }
}

// Start the game when page loads
window.addEventListener('load', () => {
    new DungeonPixelsGame();
});