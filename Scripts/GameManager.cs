using UnityEngine;
using UnityEngine.SceneManagement;

/// <summary>
/// Центральный менеджер игры: состояния, загрузка сцен, счёт.
///
/// Установка:
/// 1. Создайте пустой объект с именем "GameManager".
/// 2. Повесьте этот скрипт на него.
/// 3. В инспекторе задайте имена сцен: "menuSceneName", "gameSceneName".
/// 4. Объект можно пометить как DontDestroyOnLoad, если он должен сохраняться между сценами.
/// </summary>
public sealed class GameManager : MonoBehaviour
{
    public enum GameState
    {
        Menu,
        Playing,
        Paused
    }

    public static GameManager Instance { get; private set; }

    [Header("Scenes")]
    [SerializeField] private string menuSceneName = "MainMenu";
    [SerializeField] private string gameSceneName = "Game";

    [Header("Score")]
    [SerializeField] private int score;

    public GameState CurrentState { get; private set; } = GameState.Menu;
    public int Score => score;

    private void Awake()
    {
        if (Instance != null && Instance != this)
        {
            Destroy(gameObject);
            return;
        }

        Instance = this;
        DontDestroyOnLoad(gameObject);
        InitializeGame();
    }

    private void OnDestroy()
    {
        if (Instance == this)
        {
            Instance = null;
        }
    }

    private void InitializeGame()
    {
        score = 0;
        Time.timeScale = 1f;

        if (string.IsNullOrEmpty(menuSceneName) || SceneManager.GetActiveScene().name == menuSceneName)
        {
            SetState(GameState.Menu);
        }
        else
        {
            SetState(GameState.Playing);
        }
    }

    public void StartGame()
    {
        score = 0;
        Time.timeScale = 1f;

        if (!string.IsNullOrEmpty(gameSceneName))
        {
            SceneManager.LoadScene(gameSceneName);
        }

        SetState(GameState.Playing);
    }

    public void PauseGame()
    {
        if (CurrentState != GameState.Playing)
        {
            return;
        }

        Time.timeScale = 0f;
        SetState(GameState.Paused);
    }

    public void ResumeGame()
    {
        if (CurrentState != GameState.Paused)
        {
            return;
        }

        Time.timeScale = 1f;
        SetState(GameState.Playing);
    }

    public void ReturnToMenu()
    {
        Time.timeScale = 1f;

        if (!string.IsNullOrEmpty(menuSceneName))
        {
            SceneManager.LoadScene(menuSceneName);
        }

        SetState(GameState.Menu);
    }

    public void AddScore(int amount)
    {
        score += amount;
    }

    private void SetState(GameState newState)
    {
        CurrentState = newState;
    }
}
