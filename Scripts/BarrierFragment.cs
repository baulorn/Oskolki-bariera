using UnityEngine;

/// <summary>
/// Осколок барьера: исчезает при контакте с игроком и добавляет очки.
///
/// Установка:
/// 1. Повесьте скрипт на объект осколка.
/// 2. Добавьте на него Collider2D.
/// 3. Включите у коллайдера параметр "Is Trigger".
/// 4. В поле "points" укажите количество очков за сбор.
/// 5. Объект игрока должен иметь тег "Player".
/// </summary>
public sealed class BarrierFragment : MonoBehaviour
{
    [Header("Reward")]
    [SerializeField] private int points = 10;

    private void OnTriggerEnter2D(Collider2D collision)
    {
        if (!collision.CompareTag("Player"))
        {
            return;
        }

        if (GameManager.Instance != null)
        {
            GameManager.Instance.AddScore(points);
        }

        gameObject.SetActive(false);
    }
}
